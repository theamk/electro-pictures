#!/bin/bash
set -e -u -o pipefail
cd $(dirname $(readlink -f "$0"))

progfile=.pio/build/stm8sblue/firmware.hex
ls -lah $progfile
pio run

flash_cmd() {
    ~/.platformio/packages/tool-stm8flash/stm8flash \
        -c stlinkv2 -p stm8s103?3 "$@"
}

while true; do 
    echo Waiting for device to appear...
    wait
    
    ok=""
    while [[ "$ok" != "yy" ]]; do
        if flash_cmd -r /tmp/testread.hex |& grep -v "^Due to its file extension" | xargs echo; then
            ok="y$ok"
            play -q /usr/share/sounds/freedesktop/stereo/bell.oga &
            # Need to get 2 reads in a row for success
        else
            play -q /usr/share/sounds/freedesktop/stereo/device-removed.oga 2>/dev/null&
            ok=""
        fi
        sleep 0.5
    done
    play -q /usr/share/sounds/freedesktop/stereo/message.oga &
    if flash_cmd -s flash -w $progfile; then
        echo Success
        play -q /usr/share/sounds/freedesktop/stereo/complete.oga &
    else
        echo Failure: $?
        play -q /usr/share/sounds/freedesktop/stereo/suspend-error.oga &
    fi
    echo Getting ready for next device...
    echo
    sleep 3
done
    
    
