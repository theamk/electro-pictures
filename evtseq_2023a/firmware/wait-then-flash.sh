#!/bin/bash
set -e -u -o pipefail
echo Waiting for programmer to appear...

flash_cmd() {
    ~/.platformio/packages/tool-stm8flash/stm8flash \
        -c stlinkv2 -p stm8s103?3 "$@"
}

ok=""
while [[ "$ok" != "yy" ]]; do
    if flash_cmd -r /tmp/testread.hex |& grep -v "^Due to its file extension" | xargs echo; then
        ok="y$ok"
        # Need to get 2 reads in a row for success
    else
        ok=""
    fi
    sleep 0.5
done
pio run -t upload
flash_cmd -s flash -w .pio/build/stm8sblue/firmware.hex                                                      

