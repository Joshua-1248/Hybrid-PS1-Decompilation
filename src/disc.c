/* Disc image provider: BIN/CUE or ISO9660 synthesised from bin/game/.
 * See disc.h for the rationale. No original data is embedded here. */
#define _POSIX_C_SOURCE 200809L
#include "disc.h"
#include <ctype.h>
#include <dirent.h>
#include <errno.h>
#include <limits.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <sys/stat.h>
#include <stdarg.h>

/* Bounded formatting. Returns 0 when the result was truncated, so callers
 * that build host paths can refuse a truncated path; messages are simply
 * cut short. */
__attribute__((format(printf, 3, 4))) static int fmt(char *dst, size_t cap, const char *f, ...)
{
    va_list ap;
    va_start(ap, f);
    int n = vsnprintf(dst, cap, f, ap);
    va_end(ap);
    return n >= 0 && (size_t)n < cap;
}

#define ISO_SECTOR 2048u

enum { EXT_FORM1 = 0, EXT_RAW2336 = 1, EXT_RAW2352 = 2, EXT_XA2048 = 3, EXT_XA2304 = 4, EXT_XA2324 = 5, EXT_STR2048 = 6 };

struct DiscExtent {
    uint32_t lba, sectors;
    uint64_t size;
    int kind;
    FILE *file;
    char path[PATH_MAX];
};

uint8_t to_bcd(unsigned v) { return (uint8_t)(((v / 10) << 4) | (v % 10)); }
unsigned from_bcd(uint8_t v) { return (unsigned)(v >> 4) * 10u + (v & 15u); }

void lba_to_bcd_msf(uint32_t lba, uint8_t msf[3])
{
    uint32_t a = lba + DISC_PREGAP;
    msf[0] = to_bcd(a / (75 * 60));
    msf[1] = to_bcd((a / 75) % 60);
    msf[2] = to_bcd(a % 75);
}

static void put16(uint8_t *p, unsigned v) { p[0] = (uint8_t)v; p[1] = (uint8_t)(v >> 8); }
static void put32(uint8_t *p, uint32_t v) { for (int i = 0; i < 4; i++) p[i] = (uint8_t)(v >> (8 * i)); }
static void put16be(uint8_t *p, unsigned v) { p[0] = (uint8_t)(v >> 8); p[1] = (uint8_t)v; }
static void put32be(uint8_t *p, uint32_t v) { for (int i = 0; i < 4; i++) p[i] = (uint8_t)(v >> (24 - 8 * i)); }
static void both16(uint8_t *p, unsigned v) { put16(p, v); put16be(p + 2, v); }
static void both32(uint8_t *p, uint32_t v) { put32(p, v); put32be(p + 4, v); }
static void pad_str(uint8_t *p, size_t n, const char *s)
{
    size_t len = strlen(s);
    memset(p, ' ', n);
    memcpy(p, s, len < n ? len : n);
}

/* ------------------------------------------------------------------ */
/* Tree scan                                                           */

typedef struct Node {
    char name[64];       /* on-disc name (without ;1) */
    char path[PATH_MAX]; /* host path */
    int is_dir;
    uint64_t size;
    int kind;
    struct Node *child, *next, *parent;
    unsigned dir_number; /* path table number (dirs) */
    uint32_t lba, sectors;
} Node;

static int name_cmp(const void *a, const void *b)
{
    const Node *x = *(Node *const *)a, *y = *(Node *const *)b;
    return strcmp(x->name, y->name);
}

/* ISO9660 d-characters are upper case. The executable's path strings mix
 * case ("\front\loadsel\JOADLOAD.TIM"), but its file layer upper-cases the
 * whole path before CdSearchFile (observed: "\STARTUP\FONT.MUF;1"), and
 * libcd compares with strcmp/strncmp, so every name is stored upper case
 * regardless of host spelling. */
static void canonical(char *dst, const char *src, int is_dir)
{
    size_t i;
    for (i = 0; src[i] && i < 63; i++)
        dst[i] = (char)toupper((unsigned char)src[i]);
    (void)is_dir;
    dst[i] = 0;
}

/* Extracted retail XA files have 16 surviving 128-byte ADPCM groups per
 * 2048-byte sector. The original native playback selects file 1, channel 0..15,
 * at 2x drive speed. Reconstruct the interleaving, but never claim that the
 * omitted two groups or original subheaders are recovered. */
static int voice_name(const char *path){const char*n=strrchr(path,'/');n=n?n+1:path;return !strcasecmp(n,"GEORGE.XA")||!strcasecmp(n,"AKIKO.XA")||!strcasecmp(n,"ALIEN.XA")||!strcasecmp(n,"BRAD.XA")||!strcasecmp(n,"MISC.XA");}
static unsigned xa_stride(int k){return k==EXT_XA2048?2048:k==EXT_XA2304?2304:k==EXT_XA2324?2324:0;}
static int xa_groups(const uint8_t*p,unsigned groups){for(unsigned i=0;i<groups;i++,p+=128)if(memcmp(p,p+4,4)||memcmp(p+8,p+12,4))return 0;return 1;}
static int detect_kind(const char *path, uint64_t size)
{
    uint8_t buf[2352 * 2];
    FILE *f;
    int kind = EXT_FORM1;
    if (size == 0)
        return EXT_FORM1;
    f = fopen(path, "rb");
    if (!f)
        return EXT_FORM1;
    size_t n = fread(buf, 1, sizeof buf, f);
    fclose(f);
    static const uint8_t sync[12] = {0, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0};
    if (size % 2352 == 0 && n >= 2352 && !memcmp(buf, sync, 12))
        kind = EXT_RAW2352;
    else if (size % 2336 == 0 && n >= 2336 * 2) {
        /* XA subheader is stored twice: bytes 0-3 equal bytes 4-7, in two
         * consecutive sectors. */
        if (!memcmp(buf, buf + 4, 4) && !memcmp(buf + 2336, buf + 2340, 4) && (buf[2] & 0x60))
            kind = EXT_RAW2336;
    }
    /* The extracted retail STR files use 2048-byte sectors. Video retains
     * its 32-byte header and payload. XA retains 16 sound groups; original
     * sector subheaders and last 2 sound groups are unavailable. */
    if(kind==EXT_FORM1&&size%2048==0&&n>=4096&&
       !memcmp(buf,"\x60\x01\x01\x80",4)&&!memcmp(buf+2048,"\x60\x01\x01\x80",4)){
       const char*ext=strrchr(path,'.');if(ext&&(!strcasecmp(ext,".AV")||!strcasecmp(ext,".VID")))kind=EXT_STR2048;
    }
    if(kind==EXT_FORM1&&voice_name(path)){
        static const int kinds[]={EXT_XA2324,EXT_XA2304,EXT_XA2048};
        for(unsigned i=0;i<3;i++){unsigned stride=xa_stride(kinds[i]),groups=stride==2048?16:18;
            if(size%(stride*16)==0&&n>=stride*2&&xa_groups(buf,groups)&&xa_groups(buf+stride,groups)){kind=kinds[i];break;}
        }
    }
    return kind;
}

static Node *scan(const char *path, const char *name, int is_dir, Node *parent, unsigned *files, unsigned *dirs)
{
    Node *n = calloc(1, sizeof *n);
    if (!n)
        return NULL;
    fmt(n->path, sizeof n->path, "%s", path);
    canonical(n->name, name, is_dir);
    n->is_dir = is_dir;
    n->parent = parent;
    if (!is_dir) {
        struct stat st;
        if (stat(path, &st) == 0)
            n->size = (uint64_t)st.st_size;
        n->kind = detect_kind(path, n->size);
        (*files)++;
        return n;
    }
    (*dirs)++;
    DIR *d = opendir(path);
    if (!d)
        return n;
    Node *list[512];
    unsigned count = 0;
    struct dirent *e;
    while ((e = readdir(d)) && count < 512) {
        if (e->d_name[0] == '.')
            continue;
        char child[PATH_MAX];
        if (!fmt(child, sizeof child, "%s/%s", path, e->d_name))
            continue;
        struct stat st;
        if (stat(child, &st) != 0)
            continue;
        if (!S_ISDIR(st.st_mode) && !S_ISREG(st.st_mode))
            continue;
        Node *c = scan(child, e->d_name, S_ISDIR(st.st_mode), n, files, dirs);
        if (c)
            list[count++] = c;
    }
    closedir(d);
    qsort(list, count, sizeof list[0], name_cmp);
    for (unsigned i = count; i-- > 0;) {
        list[i]->next = n->child;
        n->child = list[i];
    }
    return n;
}

static void free_tree(Node *n)
{
    while (n) {
        Node *next = n->next;
        free_tree(n->child);
        free(n);
        n = next;
    }
}

/* ------------------------------------------------------------------ */
/* ISO9660 synthesis                                                   */

static unsigned record_len(const char *disc_name)
{
    unsigned len = 33 + (unsigned)strlen(disc_name);
    return len + (len & 1);
}

static void file_disc_name(const Node *n, char *out, size_t cap)
{
    if (n->is_dir)
        fmt(out, cap, "%s", n->name);
    else
        fmt(out, cap, "%s;1", n->name);
}

static unsigned dir_bytes(const Node *d)
{
    unsigned bytes = 34 + 34; /* "." and ".." */
    unsigned in_sector = bytes;
    for (const Node *c = d->child; c; c = c->next) {
        char nm[80];
        file_disc_name(c, nm, sizeof nm);
        unsigned r = record_len(nm);
        if (in_sector + r > ISO_SECTOR) {
            bytes += ISO_SECTOR - in_sector;
            in_sector = 0;
        }
        bytes += r;
        in_sector += r;
    }
    return bytes;
}

static void write_record(uint8_t *p, uint32_t lba, uint32_t size, int is_dir, const uint8_t *name, unsigned name_len)
{
    unsigned len = 33 + name_len;
    len += len & 1;
    memset(p, 0, len);
    p[0] = (uint8_t)len;
    both32(p + 2, lba);
    both32(p + 10, size);
    p[18] = 97; /* 1997 */
    p[19] = 1;
    p[20] = 1;
    p[25] = is_dir ? 2 : 0;
    both16(p + 28, 1);
    p[32] = (uint8_t)name_len;
    memcpy(p + 33, name, name_len);
}

static int build_iso(Disc *disc, const char *game_dir, char *err, size_t errcap)
{
    unsigned files = 0, dirs = 0;
    Node *root = scan(game_dir, "", 1, NULL, &files, &dirs);
    if (!root) {
        fmt(err, errcap, "cannot scan %s", game_dir);
        return 0;
    }
    /* Breadth-first directory list = path table order. */
    Node *dirlist[256];
    unsigned ndirs = 0;
    dirlist[ndirs++] = root;
    for (unsigned i = 0; i < ndirs; i++)
        for (Node *c = dirlist[i]->child; c; c = c->next)
            if (c->is_dir && ndirs < 256)
                dirlist[ndirs++] = c;
    for (unsigned i = 0; i < ndirs; i++)
        dirlist[i]->dir_number = i + 1;

    /* Path table */
    uint8_t ptl[ISO_SECTOR * 4], ptm[ISO_SECTOR * 4];
    unsigned ptsize = 0;
    memset(ptl, 0, sizeof ptl);
    memset(ptm, 0, sizeof ptm);

    /* Layout: 0-15 system area, 16 PVD, 17 terminator, 18-21 L table and copy,
     * 22-25 M table and copy, then directories, then files. */
    uint32_t lba = 26;
    for (unsigned i = 0; i < ndirs; i++) {
        unsigned bytes = dir_bytes(dirlist[i]);
        dirlist[i]->size = ((bytes + ISO_SECTOR - 1) / ISO_SECTOR) * ISO_SECTOR;
        dirlist[i]->sectors = (uint32_t)(dirlist[i]->size / ISO_SECTOR);
        dirlist[i]->lba = lba;
        lba += dirlist[i]->sectors;
    }
    uint32_t meta_sectors = lba;
    for (unsigned i = 0; i < ndirs; i++) {
        Node *d = dirlist[i];
        unsigned name_len = d == root ? 1 : (unsigned)strlen(d->name);
        if (ptsize + 8 + name_len + 1 > sizeof ptl)
            break;
        uint8_t *l = ptl + ptsize, *m = ptm + ptsize;
        unsigned parent = d->parent ? d->parent->dir_number : 1;
        l[0] = m[0] = (uint8_t)name_len;
        put32(l + 2, d->lba);
        put32be(m + 2, d->lba);
        put16(l + 6, parent);
        put16be(m + 6, parent);
        if (d != root) {
            memcpy(l + 8, d->name, name_len);
            memcpy(m + 8, d->name, name_len);
        }
        ptsize += 8 + name_len + (name_len & 1);
    }
    if (ptsize > ISO_SECTOR)
        fprintf(stderr, "Disc warning: path table %u bytes; libcd reads only the first 2048.\n", ptsize);

    /* Files */
    unsigned nextents = 0;
    DiscExtent *ext = calloc(files ? files : 1, sizeof *ext);
    if (!ext) {
        free_tree(root);
        fmt(err, errcap, "out of memory");
        return 0;
    }
    for (unsigned i = 0; i < ndirs; i++)
        for (Node *c = dirlist[i]->child; c; c = c->next) {
            if (c->is_dir)
                continue;
            uint32_t secs;
            if (c->kind == EXT_RAW2336)
                secs = (uint32_t)(c->size / 2336);
            else if (c->kind == EXT_RAW2352)
                secs = (uint32_t)(c->size / 2352);
            else if(xa_stride(c->kind))
                secs=(uint32_t)(c->size/xa_stride(c->kind));
            else
                secs = (uint32_t)((c->size + ISO_SECTOR - 1) / ISO_SECTOR);
            c->lba = lba;
            c->sectors = secs;
            DiscExtent *e = &ext[nextents++];
            e->lba = lba;
            e->sectors = secs;
            e->size = c->size;
            e->kind = c->kind;
            fmt(e->path, sizeof e->path, "%s", c->path);
            e->file = fopen(c->path, "rb");
            lba += secs ? secs : 1;
        }
    uint32_t total = lba + 150; /* trailing gap, as on pressed discs */

    uint8_t *meta = calloc(meta_sectors, ISO_SECTOR);
    if (!meta) {
        free(ext);
        free_tree(root);
        fmt(err, errcap, "out of memory");
        return 0;
    }
    /* PVD */
    uint8_t *pvd = meta + 16 * ISO_SECTOR;
    pvd[0] = 1;
    memcpy(pvd + 1, "CD001", 5);
    pvd[6] = 1;
    pad_str(pvd + 8, 32, "PLAYSTATION");
    pad_str(pvd + 40, 32, "HYBRID");
    both32(pvd + 80, total);
    both16(pvd + 120, 1);
    both16(pvd + 124, 1);
    both16(pvd + 128, ISO_SECTOR);
    both32(pvd + 132, ptsize);
    put32(pvd + 140, 18);
    put32(pvd + 144, 19);
    put32be(pvd + 148, 22);
    put32be(pvd + 152, 23);
    {
        uint8_t zero = 0;
        write_record(pvd + 156, root->lba, (uint32_t)root->size, 1, &zero, 1);
    }
    pad_str(pvd + 190, 128, "");
    pad_str(pvd + 318, 128, "");
    pad_str(pvd + 446, 128, "");
    pad_str(pvd + 574, 128, "");
    pad_str(pvd + 702, 37, "");
    pad_str(pvd + 739, 37, "");
    pad_str(pvd + 776, 37, "");
    for (int k = 0; k < 4; k++) {
        memset(pvd + 813 + 17 * k, '0', 16);
        pvd[813 + 17 * k + 16] = 0;
    }
    pvd[881] = 1;
    memcpy(pvd + 1024, "CD-XA001", 8);
    uint8_t *term = meta + 17 * ISO_SECTOR;
    term[0] = 255;
    memcpy(term + 1, "CD001", 5);
    term[6] = 1;
    memcpy(meta + 18 * ISO_SECTOR, ptl, ISO_SECTOR);
    memcpy(meta + 19 * ISO_SECTOR, ptl, ISO_SECTOR);
    memcpy(meta + 22 * ISO_SECTOR, ptm, ISO_SECTOR);
    memcpy(meta + 23 * ISO_SECTOR, ptm, ISO_SECTOR);

    /* Directory extents */
    for (unsigned i = 0; i < ndirs; i++) {
        Node *d = dirlist[i];
        uint8_t *p = meta + (size_t)d->lba * ISO_SECTOR;
        unsigned off = 0;
        uint8_t dot = 0, dotdot = 1;
        Node *parent = d->parent ? d->parent : root;
        write_record(p + off, d->lba, (uint32_t)d->size, 1, &dot, 1);
        off += 34;
        write_record(p + off, parent->lba, (uint32_t)parent->size, 1, &dotdot, 1);
        off += 34;
        unsigned entries = 2;
        for (Node *c = d->child; c; c = c->next) {
            char nm[80];
            file_disc_name(c, nm, sizeof nm);
            unsigned r = record_len(nm);
            if ((off % ISO_SECTOR) + r > ISO_SECTOR)
                off += ISO_SECTOR - (off % ISO_SECTOR);
            uint32_t size = c->is_dir ? (uint32_t)c->size
                          : c->kind == EXT_FORM1 ? (uint32_t)c->size : c->sectors * ISO_SECTOR;
            write_record(p + off, c->lba, size, c->is_dir, (const uint8_t *)nm, (unsigned)strlen(nm));
            off += r;
            if (++entries > 64 && off <= ISO_SECTOR)
                fprintf(stderr, "Disc warning: directory %s has more than 64 entries; libcd caches 64.\n", d->path);
        }
        if (d->size > ISO_SECTOR)
            fprintf(stderr, "Disc warning: directory %s spans %u sectors; libcd reads only the first.\n", d->path, d->sectors);
    }

    disc->meta = meta;
    disc->meta_sectors = meta_sectors;
    disc->extents = ext;
    disc->extent_count = nextents;
    disc->files = files;
    disc->directories = dirs;
    disc->track_count = 1;
    disc->track[1].audio = 0;
    disc->track[1].start = 0;
    disc->track[1].length = total;
    disc->lead_out = total;
    free_tree(root);
    return 1;
}

/* ------------------------------------------------------------------ */
/* WAV audio tracks                                                    */

#include "wav_pcm.h"

static void add_music_tracks(Disc *disc, const char *root)
{
    /* Japanese retail: tracks 02–06. Preserve physical numbering even when
     * a WAV is absent; later files must not disappear or be renumbered. */
    int last=1;
    for(int t=2;t<=6;t++){
        char path[PATH_MAX]; FILE *f=NULL;
        const char *dirs[]={"music","bin/music"};
        for(int k=0;k<2;k++){
            if(!fmt(path,sizeof path,"%s/%s/%02d-Track%02d.wav",root,dirs[k],t,t))continue;
            struct stat st;
            if(stat(path,&st)==0){f=fopen(path,"rb");last=t;break;}
            if(errno!=ENOENT&&errno!=ENOTDIR){last=t;break;}
        }
        uint64_t off=0,bytes=0;
        if(f&&!wav_pcm_info(f,&off,&bytes)){
            fprintf(stderr,"Disc warning: invalid PCM WAV %s\n",path);fclose(f);f=NULL;
        }
        DiscTrack *tr=&disc->track[t];tr->audio=1;tr->missing=!f;tr->file=f;tr->pcm_offset=off;tr->pcm_bytes=bytes;
    }
    for(int t=2;t<=last;t++){
        DiscTrack *tr=&disc->track[t];
        tr->start=disc->lead_out+DISC_PREGAP;
        tr->length=tr->missing?75:(uint32_t)((tr->pcm_bytes+DISC_SECTOR_RAW-1)/DISC_SECTOR_RAW);
        disc->lead_out=tr->start+tr->length;disc->track_count=t;
        if(tr->missing)fprintf(stderr,"Disc warning: CD audio track %02d missing; no substitution\n",t);
        else fprintf(stderr,"Disc audio track %02d: LBA %u, %u sectors\n",t,tr->start,tr->length);
    }
}

/* ------------------------------------------------------------------ */
/* BIN/CUE                                                             */

static int parse_msf(const char *s, uint32_t *lba)
{
    unsigned m, sec, f;
    if (sscanf(s, "%u:%u:%u", &m, &sec, &f) != 3 || m>99 || sec>=60 || f>=75)
        return 0;
    *lba = (m * 60 + sec) * 75 + f;
    return 1;
}

static int open_cue(Disc *disc, const char *cue, char *err, size_t errcap)
{
    FILE *c=fopen(cue,"r");if(!c){fmt(err,errcap,"cannot open %s",cue);return 0;}
    char line[1024],dir[PATH_MAX];fmt(dir,sizeof dir,"%s",cue);
    char *slash=strrchr(dir,'/');if(slash)slash[1]=0;else dir[0]=0;
    FILE *cur=NULL,*files[DISC_MAX_TRACKS+1]={0};
    uint32_t file_sectors[DISC_MAX_TRACKS+1]={0},idx0[DISC_MAX_TRACKS+1]={0},idx1[DISC_MAX_TRACKS+1]={0},gap[DISC_MAX_TRACKS+1]={0},post[DISC_MAX_TRACKS+1]={0};
    int file_id[DISC_MAX_TRACKS+1]={0},has0[DISC_MAX_TRACKS+1]={0},has1[DISC_MAX_TRACKS+1]={0};
    int nf=0,t=0,ok=0;const char *why="invalid CUE structure";
    while(fgets(line,sizeof line,c)){
        char *p=line;while(isspace((unsigned char)*p))p++;
        if(!strncasecmp(p,"FILE ",5)){
            char *q1=strchr(p,'"'),*q2=q1?strchr(q1+1,'"'):NULL;char type[32],path[PATH_MAX];
            if(!q1||!q2||sscanf(q2+1,"%31s",type)!=1||strcasecmp(type,"BINARY")||nf>=DISC_MAX_TRACKS){why="CUE requires quoted BINARY files";goto done;}
            *q2=0;if(!fmt(path,sizeof path,"%s%s",q1[1]=='/'?"":dir,q1+1)){why="image path too long";goto done;}
            cur=fopen(path,"rb");if(!cur){why="cannot open CUE image file";goto done;}
            files[++nf]=cur;
            if(fseek(cur,0,SEEK_END)){why="cannot size image file";goto done;}
            long size=ftell(cur);if(size<=0||size%DISC_SECTOR_RAW||size/DISC_SECTOR_RAW>UINT32_MAX){why="image must contain whole 2352-byte sectors";goto done;}
            file_sectors[nf]=(uint32_t)(size/DISC_SECTOR_RAW);
        }else if(!strncasecmp(p,"TRACK ",6)){
            int n;char type[32];if(!cur||sscanf(p,"%*s %d %31s",&n,type)!=2||n!=t+1||n>DISC_MAX_TRACKS)goto done;
            t=n;DiscTrack *tr=&disc->track[t];tr->audio=!strcasecmp(type,"AUDIO");
            if(!tr->audio&&strcasecmp(type,"MODE2/2352")&&strcasecmp(type,"MODE1/2352")){why="unsupported CUE track type";goto done;}
            tr->file=cur;file_id[t]=nf;
        }else if(!strncasecmp(p,"INDEX ",6)){
            int index;char msf[32];uint32_t rel;if(!t||sscanf(p,"%*s %d %31s",&index,msf)!=2||!parse_msf(msf,&rel))goto done;
            if(index==0){idx0[t]=rel;has0[t]=1;}else if(index==1){idx1[t]=rel;has1[t]=1;}
        }else if(!strncasecmp(p,"PREGAP ",7)){
            if(!t||!parse_msf(p+7,&gap[t]))goto done;
        }else if(!strncasecmp(p,"POSTGAP ",8)){
            if(!t||!parse_msf(p+8,&post[t]))goto done;
        }
    }
    if(!t||!nf)goto done;
    /* Track ranges are based on file offsets, not on the next INDEX 01
     * across a file boundary. Exclude the next track's INDEX 00 pregap. */
    uint64_t base=0,virtual_gap=0;
    for(int i=1;i<=t;i++){
        int id=file_id[i];if(i>1&&id!=file_id[i-1])base+=file_sectors[file_id[i-1]];
        if(!has1[i]||idx1[i]>=file_sectors[id]||(has0[i]&&idx0[i]>idx1[i]))goto done;
        uint32_t end=file_sectors[id];
        if(i<t&&file_id[i+1]==id)end=has0[i+1]?idx0[i+1]:idx1[i+1];
        if(end<=idx1[i]||end>file_sectors[id])goto done;
        virtual_gap+=gap[i];
        uint64_t start=base+virtual_gap+idx1[i];if(start>UINT32_MAX||start+end-idx1[i]+post[i]>UINT32_MAX)goto done;
        DiscTrack *tr=&disc->track[i];tr->start=(uint32_t)start;tr->length=end-idx1[i];tr->file_offset=(uint64_t)idx1[i]*DISC_SECTOR_RAW;
        virtual_gap+=post[i];disc->lead_out=tr->start+tr->length+post[i];
    }
    disc->track_count=t;ok=1;
 done:
    fclose(c);if(!ok){for(int i=1;i<=nf;i++)fclose(files[i]);memset(disc->track,0,sizeof disc->track);disc->track_count=0;fmt(err,errcap,"%s",why);}return ok;
}

/* ------------------------------------------------------------------ */

static int find_cue(const char *root, char *out, size_t cap)
{
    const char *dirs[] = {"bin/disc", "bin", "disc", "."};
    for (int k = 0; k < 4; k++) {
        char dir[PATH_MAX];
        if (!fmt(dir, sizeof dir, "%s/%s", root, dirs[k]))
            continue;
        DIR *d = opendir(dir);
        if (!d)
            continue;
        struct dirent *e;
        while ((e = readdir(d))) {
            size_t n = strlen(e->d_name);
            if (n > 4 && !strcasecmp(e->d_name + n - 4, ".cue")) {
                int ok = fmt(out, cap, "%s/%s", dir, e->d_name);
                closedir(d);
                if (ok)
                    return 1;
                break;
            }
        }
        closedir(d);
    }
    return 0;
}

static void index_raw_character_voice(Disc *disc);

int disc_open(Disc *disc, const char *root)
{
    char err[256] = "", path[PATH_MAX];
    memset(disc, 0, sizeof *disc);
    if (find_cue(root, path, sizeof path)) {
        if (open_cue(disc, path, err, sizeof err)) {
            disc->present = 1;
            index_raw_character_voice(disc);
            fmt(disc->description, sizeof disc->description, "BIN/CUE image %s (%d tracks)", path, disc->track_count);
            return 1;
        }
        fmt(disc->description, sizeof disc->description, "BIN/CUE image rejected: %s", err);
        return 0;
    }
    const char *dirs[] = {"bin/game", "game"};
    for (int k = 0; k < 2; k++) {
        fmt(path, sizeof path, "%s/%s", root, dirs[k]);
        struct stat st;
        if (stat(path, &st) || !S_ISDIR(st.st_mode))
            continue;
        if (!build_iso(disc, path, err, sizeof err)) {
            fmt(disc->description, sizeof disc->description, "cannot build disc from %s: %s", path, err);
            return 0;
        }
        add_music_tracks(disc, root);
        disc->present = 1;
        disc->synthesized = 1;
        unsigned truncated=0;for(unsigned i=0;i<disc->extent_count;i++)truncated+=disc->extents[i].kind==EXT_XA2048;
        if(truncated)fprintf(stderr,"XA audio: %u extracted voice files have only 16 of 18 sound groups per sector; use original BIN/CUE or complete XA sectors for fidelity.\n",truncated);
        fmt(disc->description, sizeof disc->description,
                 "ISO9660 synthesised from %s (%u files, %u directories, %u data sectors, %d audio tracks)",
                 path, disc->files, disc->directories, disc->track[1].length, disc->track_count - 1);
        return 1;
    }
    fmt(disc->description, sizeof disc->description, "no disc: neither a .cue image nor bin/game/ was found under %s", root);
    return 0;
}

void disc_close(Disc *disc)
{
    for (unsigned i = 0; i < disc->extent_count; i++)
        if (disc->extents[i].file)
            fclose(disc->extents[i].file);
    FILE *last = NULL;
    for (int t = 1; t <= disc->track_count; t++)
        if (disc->track[t].file && disc->track[t].file != last) {
            last = disc->track[t].file;
            fclose(last);
        }
    free(disc->extents);
    free(disc->meta);
    memset(disc, 0, sizeof *disc);
}

int disc_track_of(const Disc *disc, uint32_t lba)
{
    for (int t = disc->track_count; t >= 1; t--)
        if (lba >= disc->track[t].start)
            return lba < disc->lead_out ? t : 0;
    return 1; /* pregap of track 1 */
}

uint32_t disc_play_position(const Disc *disc, uint32_t lba)
{
    /* CdGetToc stores a zero frame byte. Only correct exact whole-second
     * addresses matching a reported audio track start, not arbitrary seeks. */
    if((lba+DISC_PREGAP)%75)return lba;
    for(int t=2;t<=disc->track_count;t++){
        const DiscTrack *tr=&disc->track[t];
        if(tr->audio && tr->start/75==lba/75)return tr->start;
    }
    return lba;
}

static void mode2_header(uint8_t *s, uint32_t lba)
{
    memset(s, 0xff, 12);
    s[0] = 0;
    s[11] = 0;
    lba_to_bcd_msf(lba, s + 12);
    s[15] = 2;
}

static void form1(uint8_t *s, uint32_t lba, uint8_t submode)
{
    mode2_header(s, lba);
    s[16] = s[20] = 0;    /* file */
    s[17] = s[21] = 0;    /* channel */
    s[18] = s[22] = submode;
    s[19] = s[23] = 0;    /* coding */
}

int disc_read(Disc *disc, uint32_t lba, uint8_t out[DISC_SECTOR_RAW])
{
    memset(out, 0, DISC_SECTOR_RAW);
    if (!disc->present || lba >= disc->lead_out)
        return 0;
    int t = disc_track_of(disc, lba);
    DiscTrack *tr = &disc->track[t ? t : 1];
    if (!disc->synthesized) {
        if (lba < tr->start || lba-tr->start>=tr->length) /* pregap / postgap */
            return 1;
        if (!tr->file)
            return 1;
        uint64_t off = tr->file_offset + (uint64_t)(lba - tr->start) * DISC_SECTOR_RAW;
        if (fseek(tr->file, (long)off, SEEK_SET) == 0)
            (void)!fread(out, 1, DISC_SECTOR_RAW, tr->file);
        return 1;
    }
    if (tr->audio) {
        if (lba < tr->start)
            return 1; /* silent pregap */
        uint64_t off = (uint64_t)(lba - tr->start) * DISC_SECTOR_RAW;
        if (tr->file && off < tr->pcm_bytes && fseek(tr->file, (long)(tr->pcm_offset + off), SEEK_SET) == 0) {
            uint64_t n = tr->pcm_bytes - off;
            (void)!fread(out, 1, n < DISC_SECTOR_RAW ? (size_t)n : DISC_SECTOR_RAW, tr->file);
        }
        return 1;
    }
    if (lba < disc->meta_sectors) {
        form1(out, lba, (lba == 17) ? 0x89 : 0x08);
        memcpy(out + 24, disc->meta + (size_t)lba * ISO_SECTOR, ISO_SECTOR);
        return 1;
    }
    /* binary search extents */
    unsigned lo = 0, hi = disc->extent_count;
    while (lo < hi) {
        unsigned m = (lo + hi) / 2;
        if (disc->extents[m].lba + (disc->extents[m].sectors ? disc->extents[m].sectors : 1) <= lba)
            lo = m + 1;
        else
            hi = m;
    }
    if (lo < disc->extent_count && lba >= disc->extents[lo].lba && lba < disc->extents[lo].lba + disc->extents[lo].sectors) {
        DiscExtent *e = &disc->extents[lo];
        uint32_t idx = lba - e->lba;
        if (e->kind == EXT_RAW2352) {
            if (e->file && fseek(e->file, (long)idx * 2352, SEEK_SET) == 0)
                (void)!fread(out, 1, 2352, e->file);
            mode2_header(out, lba); /* original MSF replaced by synthesised position */
            out[15] = 2;
        } else if (e->kind == EXT_RAW2336) {
            mode2_header(out, lba);
            if (e->file && fseek(e->file, (long)idx * 2336, SEEK_SET) == 0)
                (void)!fread(out + 16, 1, 2336, e->file);
        } else if(e->kind==EXT_STR2048){
            form1(out,lba,0x48); /* realtime data */
            if(e->file&&fseek(e->file,(long)idx*ISO_SECTOR,SEEK_SET)==0){
                size_t n=fread(out+24,1,ISO_SECTOR,e->file);
                if(n==ISO_SECTOR&&memcmp(out+24,"\x60\x01\x01\x80",4)&&xa_groups(out+24,16)){
                    /* One XA sector every 16 sectors at 2x is mono 37.8 kHz
                     * 4-bit. File/channel are reconstructed, not original.
                     * The missing sound groups stay zero. */
                    out[16]=out[20]=1;out[17]=out[21]=0;out[18]=out[22]=0x64;out[19]=out[23]=0;
                }
            }
        } else if(xa_stride(e->kind)){
            unsigned stride=xa_stride(e->kind),groups=stride==2048?16:18;
            mode2_header(out,lba);out[16]=out[20]=1;out[17]=out[21]=(uint8_t)(idx%16);out[18]=out[22]=0x64;out[19]=out[23]=0;
            if(e->file&&fseek(e->file,(long)idx*stride,SEEK_SET)==0)(void)!fread(out+24,1,stride,e->file);
            if(!xa_groups(out+24,groups))memset(out+24,0,stride);
            /* missing groups are silence, not invented original audio */
        } else {
            form1(out, lba, idx + 1 == e->sectors ? 0x89 : 0x08);
            if (e->file && fseek(e->file, (long)idx * ISO_SECTOR, SEEK_SET) == 0)
                (void)!fread(out + 24, 1, ISO_SECTOR, e->file);
        }
        return 1;
    }
    form1(out, lba, 0x08); /* gap / trailing area */
    return 1;
}

/* The alias must be on the actual mounted synthetic disc, not merely on
 * the host filesystem. Never redirect a raw BIN/CUE to a nonexistent file. */
int disc_has_asset(const Disc*d,const char*iso){
 if(!d->synthesized||!iso||*iso!='\\')return 0;
 size_t len=strcspn(iso,";");if(len>=128)return 0;
 char path[128];for(size_t i=0;i<len;i++)path[i]=iso[i]=='\\'?'/':iso[i];path[len]=0;
 for(unsigned i=0;i<d->extent_count;i++){
  const char*p=d->extents[i].path;size_t n=strlen(p);
  if(n>=len&&!strcasecmp(p+n-len,path))return 1;
 }
 return 0;
}
int disc_character_voice(const Disc *disc,uint32_t lba){
 if(!disc->synthesized){
  for(unsigned i=0;i<4;i++)if(lba>=disc->voice_start[i]&&lba<disc->voice_end[i])return 1;
  return 0;
 }
 unsigned lo=0,hi=disc->extent_count;while(lo<hi){unsigned m=(lo+hi)/2;const DiscExtent *e=&disc->extents[m];if(e->lba+e->sectors<=lba)lo=m+1;else hi=m;}
 if(lo>=disc->extent_count)return 0;const DiscExtent *e=&disc->extents[lo];if(lba<e->lba)return 0;
 const char *n=strrchr(e->path,'/');n=n?n+1:e->path;
 return !strcasecmp(n,"GEORGE.XA")||!strcasecmp(n,"AKIKO.XA")||!strcasecmp(n,"ALIEN.XA")||!strcasecmp(n,"BRAD.XA");
}

uint32_t disc_reconstructed_xa_end(const Disc *disc,uint32_t lba){
 if(!disc->synthesized)return 0;
 unsigned lo=0,hi=disc->extent_count;
 while(lo<hi){unsigned m=(lo+hi)/2;const DiscExtent *e=&disc->extents[m];if(e->lba+e->sectors<=lba)lo=m+1;else hi=m;}
 if(lo>=disc->extent_count)return 0;
 const DiscExtent *e=&disc->extents[lo];
 return lba>=e->lba&&xa_stride(e->kind)?e->lba+e->sectors:0;
}
/* Bounded ISO9660 data-file lookup, independent of guest CD head position. */
static uint32_t file_le32(const uint8_t *p){return (uint32_t)p[0]|(uint32_t)p[1]<<8|(uint32_t)p[2]<<16|(uint32_t)p[3]<<24;}
static unsigned file_le16(const uint8_t *p){return p[0]|(unsigned)p[1]<<8;}
static const uint8_t *file_sector(Disc *d,uint32_t lba,uint8_t raw[2352]){
 if(disc_track_of(d,lba)!=1||!disc_read(d,lba,raw))return NULL;
 if(raw[15]==1)return raw+16;
 if(raw[15]==2&&!(raw[18]&0x20))return raw+24;
 return NULL;
}
static int file_extent(Disc *d,const char *path,uint32_t *lba,uint32_t *size){
 uint8_t raw[2352];const uint8_t *p=file_sector(d,16,raw);
 if(!p||p[0]!=1||memcmp(p+1,"CD001",5)||p[156]<34)return 0;
 uint32_t base=file_le32(p+158),len=file_le32(p+166);
 while(*path){
  while(*path=='/')path++;
  size_t n=strcspn(path,"/");if(!n||!len||len>4u*1024*1024)return 0;
  int found=0;uint32_t next=0,bytes=0;
  for(uint32_t pos=0;pos<len&&!found;){
   if(base>UINT32_MAX-pos/2048)return 0;
   p=file_sector(d,base+pos/2048,raw);if(!p)return 0;
   uint32_t off=pos%2048;unsigned rec=p[off];if(!rec){pos+=2048-off;continue;}
   if(rec<34||rec>2048-off||rec>len-pos)return 0;
   const uint8_t *r=p+off;unsigned id=r[32];if(id>rec-33)return 0;
   unsigned k=0;while(k<id&&r[33+k]!=';')k++;
   if(k==n&&!strncasecmp((const char*)r+33,path,n)&&!!(r[25]&2)==!!path[n]){
    next=file_le32(r+2);bytes=file_le32(r+10);found=1;
   }
   pos+=rec;
  }
  if(!found)return 0;
  base=next;len=bytes;path+=n;
 }
 *lba=base;*size=len;return 1;
}
/* Hybrid's character XA files occupy 2048-byte logical ISO blocks even
 * though the physical Mode 2 Form 2 sectors carry more audio data. Only
 * index the four named files, not MISC.XA, movies or CDDA. Unknown layouts
 * remain protected by the native request hook rather than guessing LBAs. */
static void index_raw_character_voice(Disc *d){
 static const char *const paths[]={"/GUNS/GEORGE.XA","/GUNS/AKIKO.XA","/GUNS/ALIEN.XA","/GUNS/BRAD.XA"};
 if(d->track_count<1||d->track[1].audio||d->track[1].start)return;
 for(unsigned i=0;i<4;i++){
  uint32_t lba=0,len=0;uint8_t raw[2352];
  if(!file_extent(d,paths[i],&lba,&len)||!len||len%ISO_SECTOR)continue;
  uint32_t count=len/ISO_SECTOR;
  if(lba>=d->track[1].length||count>d->track[1].length-lba)continue;
  if(!disc_read(d,lba,raw)||raw[15]!=2||(raw[18]&0x24)!=0x24||memcmp(raw+16,raw+20,4))continue;
  if(!disc_read(d,lba+count-1,raw)||raw[15]!=2||(raw[18]&0x24)!=0x24||memcmp(raw+16,raw+20,4))continue;
  d->voice_start[i]=lba;d->voice_end[i]=lba+count;
 }
}
static int file_slice(Disc*d,uint32_t lba,uint32_t total,uint32_t offset,uint8_t*out,size_t n){
 if(offset>total||n>total-offset)return 0;
 while(n){uint8_t raw[2352];if(lba>UINT32_MAX-offset/2048)return 0;
  const uint8_t*p=file_sector(d,lba+offset/2048,raw);if(!p)return 0;
  unsigned off=offset%2048;size_t k=2048-off;if(k>n)k=n;
  memcpy(out,p+off,k);out+=k;n-=k;offset+=(uint32_t)k;
 }return 1;
}
size_t disc_magic_sample(Disc*d,unsigned bank,uint8_t*out,size_t cap){
 if(bank>=4)return 0;
 char path[32];uint32_t lba,len,vlba,vlen;
 snprintf(path,sizeof path,"/SFX/CHAR%u.VH",bank);
 if(!file_extent(d,path,&lba,&len)||len!=38432)return 0;
 uint8_t vh[38432];if(!file_slice(d,lba,len,0,vh,sizeof vh)||memcmp(vh,"pBAV",4)||file_le16(vh+18)!=70)return 0;
 if(vh[32+7*16]!=1||file_le16(vh+32+2048+7*512+22)!=8)return 0;
 const uint8_t *sizes=vh+len-512;uint32_t offset=0;
 for(unsigned i=0;i<8;i++)offset+=8*file_le16(sizes+2*i);
 unsigned bytes=8*file_le16(sizes+16);
 if(!bytes||bytes>cap||(bytes&15)||(offset&15))return 0;
 snprintf(path,sizeof path,"/SFX/CHAR%u.VB",bank);
 if(!file_extent(d,path,&vlba,&vlen)||!file_slice(d,vlba,vlen,offset,out,bytes))return 0;
 return bytes;
}
