#!/bin/sh

cd "$(dirname ${0})" || exit 1

./vtprocess &
sleep 1
./vtsetwait &
killall vtprocess &

ps -e | ( grep -q vtsetwait && echo 'VT_WAITACTIVE waits forever' )
