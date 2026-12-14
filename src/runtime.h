#ifndef HYBRID_PC_RUNTIME_H
#define HYBRID_PC_RUNTIME_H
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include "mdec_state.h"
#define RAM_SIZE 0x200000u
#define LOAD_BASE 0x80010000u
#define ENTRY 0x8006c8c0u
#define RETURN_PC 0xffffffffu
/* Projection metadata is keyed by the exact RAM word written by SWC2, never
 * by screen coordinate alone. A collision in the bounded cache loses metadata
 * and falls back to original rendering. */
typedef struct { double x,y,invz; uint32_t word; } PCVertex;
typedef struct { PCVertex v; uint32_t addr; uint32_t frame; } PCVertexTag;
#define PC_VERTEX_TAGS 32768u
typedef struct { uint32_t r[32],hi,lo,pc,at,ldval,ldreg; uint64_t steps,limit,c_calls,aot_blocks,platform_calls,c_to_aot_calls; int stopped; char reason[160]; uint8_t ram[RAM_SIZE]; /* Host service state; original AOT field offsets unchanged. */ uint32_t irq_status,irq_mask,dpcr,dicr,irq_hook,irq_enabled,pad_clear,rcnt_clear[4],timer_mode[3],timer_count[3],timer_target[3],cd_bios_detached; uint32_t gpu_status,gpu_read,gpu_env[6],gpu_display[4],gpu_dma[3],gpu_cmd[3],gpu_words,gpu_need,gpu_transfer,gpu_x,gpu_y,gpu_w,gpu_h,gpu_pos; uint16_t vram[1024*512]; uint32_t gte_data[32],gte_ctrl[32],cop0_status,gte_patch_active; uint8_t scratchpad[1024]; uint32_t otc_dma[3]; uint32_t timing_active, video_line, video_phase, timer1_released, irq_active, irq_saved[32], irq_pc, irq_at, irq_hi, irq_lo, irq_sr, irq_enable_saved; uint64_t video_steps, vblanks, irq_deliveries; /* R10 device state */ void *cd_state; uint32_t memctl[16]; uint32_t ram_size_reg; uint64_t irq_counts[11]; uint64_t gte_cmds; uint64_t yield_at; uint32_t exec_depth; uint32_t irq_hook_reset, reset_request; /* R11 root-counter state */ uint32_t timer2_subcycles,timer2_fired; uint64_t timer2_callbacks; /* R17 independent device clock */ uint64_t device_steps,device_cursor,device_synced; uint32_t clock_percent,clock_remainder; uint32_t give_pending,pc_modern_scope,kill_pending; PCVertex pc_sxy[3]; PCVertexTag pc_vertex_tags[PC_VERTEX_TAGS]; uint64_t pc_precise_triangles,pc_affine_triangles; uint32_t boot_phase; MdecState mdec; } H;
void stop(H*,const char*,uint32_t);
uint32_t readmem(H*,uint32_t,unsigned);
void writemem(H*,uint32_t,uint32_t,unsigned);
uint8_t *ram_ptr(H*,uint32_t,size_t);
void tick(H*,unsigned,uint32_t,unsigned,uint32_t);
void md(H*,uint32_t,uint32_t,int,int);
uint32_t merge_load(H*,uint32_t,uint32_t,unsigned,int);
void merge_store(H*,uint32_t,uint32_t,int);
int aot_dispatch(H*);
int code_overlap(uint32_t,unsigned);
int native_dispatch(H*);
int platform_dispatch(H*);
int bios_timer2_event(H*);
int platform_read(H*,uint32_t,unsigned,uint32_t*);
int platform_write(H*,uint32_t,unsigned,uint32_t);
void timing_sync(H*);
uint64_t device_now(H*);
void clock_set_percent(H*,unsigned);
uint64_t clock_frame_budget(H*,uint64_t);
int timing_irq(H*);
void gpu_reset(H*);
int gpu_frame(H*,uint32_t*,int*,int*);
int gpu_read_port(H*,uint32_t,uint32_t*);
int gpu_write_port(H*,uint32_t,uint32_t);
uint32_t gte_read(H*,unsigned,int);
void gte_write(H*,unsigned,int,uint32_t);
void pc_store_sxy(H*,uint32_t,unsigned);
void pc_vertex_invalidate(H*,uint32_t,size_t);
PCVertex pc_vertex_read(H*,uint32_t,uint32_t);
void gte_nclip(H*);
void gte_cmd(H*,uint32_t);
void execute(H*,int);
void pc_confirm_prompts(H*);
void pc_language_path(H*);
void pc_language_menu(H*);
/* R10 devices */
void cdrom_set_root(const char*);
void cdrom_free(H*);
int machine_reset(H*);
int cdrom_read(H*,uint32_t,unsigned,uint32_t*);
int cdrom_write(H*,uint32_t,unsigned,uint32_t);
void cdrom_update(H*);
/* Caller has just sampled device_now; no intervening guest execution. */
void cdrom_update_at(H*,uint64_t);
const char *cdrom_disc_description(H*);
void cdrom_stats(H*,uint64_t*,uint64_t*,uint64_t*);
int spu_read(H*,uint32_t,unsigned,uint32_t*);
int spu_write(H*,uint32_t,unsigned,uint32_t);
void spu_update(H*);
void pc_grant_inventory(H*);
int pc_grant_inventory_if_live(H*);
uint32_t call_aot4(H*,uint32_t,uint32_t,uint32_t,uint32_t,uint32_t);
int load_exe(H*,const char*);
#define R(n) (h->r[(n)])
#define W(n,v) tick(h,n,(uint32_t)(v),0,0)
#define L(n,v) tick(h,0,0,n,(uint32_t)(v))
#define T() tick(h,0,0,0,0)
#define AT(a) do { h->at=(a); if(h->stopped || h->steps>=h->limit) { if(!h->stopped) stop(h,"instruction budget",h->at); return; } } while(0)

int pc_manual_pitch(H*h);
void pc_crosshair_reset(void);
int pc_crosshair_live(H*h);
uint16_t pc_modern_pad(uint16_t actions);
int pc_full_noclip(H*h);
int pc_enemy_candidate(H*h,uint32_t a);
void pc_kill_enemies(H*h);
#endif
