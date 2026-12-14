"""Local read-only TOML compatibility for decomp-permuter on Python >=3.11."""
import tomllib

def load(f):
    if hasattr(f, 'read'):
        data=f.read()
    else:
        with open(f,'rb') as stream: data=stream.read()
    return tomllib.loads(data.decode('utf-8') if isinstance(data,bytes) else data)
