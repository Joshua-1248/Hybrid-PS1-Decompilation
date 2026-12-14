#!/usr/bin/env bash
set -euo pipefail
if [[ $# != 3 ]]; then echo 'Usage: run_refactored_entity_oracle.sh PROJECT P69.EXE SLPS_011.02' >&2; exit 2; fi
D=$(cd -- "$(dirname -- "$0")/.." && pwd)
P=$(realpath "$1"); ROM=$(realpath "$2"); BOOT=$(realpath "$3")
cd "$P"
echo "968f3ed561728c4212b44a3593fcf4d5331f9858a6a482e78ba8581bb5b32401  $ROM" | sha256sum -c -
echo "b909e1b1edf50800a5d0f7e117d85f44f34a2be6b45fc8aebec41e3d672fa6a6  $BOOT" | sha256sum -c -
echo '73c77af3b5d43e66675d45459b5fa3c9e6b0ebd8557449e820a73c28180d6093  reference/jp_layout.csv' | sha256sum -c -
if [[ ${REUSE_OBJECTS:-0} != 1 ]]; then make generate BASEROM="$ROM"; fi
for cc in gcc clang; do
 if [[ ${REUSE_OBJECTS:-0} == 1 ]]; then build="build/$cc"; else
  build="build/r179_$cc"
  make -j4 binary CC="$cc" BUILD="$build" BASEROM="$ROM" BOOTROM="$BOOT" GENOPT=-O1
 fi
 mapfile -t objects < <(find "$build" -maxdepth 1 -name '*.o' ! -name main.o ! -name '*profile*' | sort)
 "$cc" -DR179_HOST -std=c11 -O2 -fwrapv -fno-strict-aliasing -fsanitize=undefined -fno-sanitize-recover=all -Isrc -Inew -I"$D/tests/r178" -I"$D/target_candidates" \
  "$D/tests/r178/test_r178_entities.c" "$D"/target_candidates/*.c "${objects[@]}" -lcrypto -ldl -pthread -lm -o "$build/test_r179_entities"
 "$build/test_r179_entities" "$ROM"
done
