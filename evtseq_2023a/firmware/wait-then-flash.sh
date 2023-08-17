#!/bin/bash
set -e -u -o pipefail
cd $(dirname "$0")  # no "readlink -f", allow symlinks

if [[ "${WF_NOBUILD:-}" == "" ]]; then
    pio run
    cp $PWD/.pio/build/stm8sblue/firmware.hex firmware.hex
fi
progfile=$PWD/firmware.hex
ls -lah $progfile

flash_cmd() {
    ~/.platformio/packages/tool-stm8flash/stm8flash \
        -c stlinkv2 -p stm8s103?3 "$@"
}

play_sound() {
    play -q "$1" 2> >(grep -v "play WARN alsa: can't encode 0-bit Unknown or not applicable") &
}

while true; do 
    echo Waiting for device to appear...
    wait
    
    ok=""
    while [[ "$ok" != "yy" ]]; do
        if flash_cmd -r /tmp/testread.hex |& grep -v "^Due to its file extension" | xargs echo; then
            ok="y$ok"
            play_sound /usr/share/sounds/freedesktop/stereo/bell.oga 
            # Need to get 2 reads in a row for success
        else
            play_sound /usr/share/sounds/freedesktop/stereo/device-removed.oga
            ok=""
            sleep 0.5
        fi
    done
    play_sound /usr/share/sounds/freedesktop/stereo/message.oga
    if flash_cmd -s flash -w $progfile; then
        echo Success
        play_sound /usr/share/sounds/freedesktop/stereo/complete.oga
    else
        echo Failure: $?
        play_sound /usr/share/sounds/freedesktop/stereo/suspend-error.oga
    fi
    echo Getting ready for next device...
    echo
    sleep ${WF_DELAY:-3}
done
    
    
