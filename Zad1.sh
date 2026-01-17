#!/bin/bash

FIFO="system_log.fifo"
READER_PID=""

# Sprzątanie: zakończ reader i usuń FIFO
cleanup() {
    if [ -n "$READER_PID" ]; then
        kill "$READER_PID" 2>/dev/null
        wait "$READER_PID" 2>/dev/null
    fi
    if [ -n "$FIFO" ] && [ -p "$FIFO" ]; then
        rm -f "$FIFO"
    fi
    exit 0
}

trap cleanup SIGINT EXIT

# 1. Utwórz FIFO
if [ -p "$FIFO" ]; then
    rm -f "$FIFO"
fi
mkfifo "$FIFO" || exit 1

# 2. Proces "serwera" czyta z FIFO i dodaje [LOG]
(
    while read -r line; do
        echo "[LOG] $line"
    done < "$FIFO"
) &
READER_PID=$!

exec 3>"$FIFO"
printf "System start\n" >&3
sleep 1
printf "Połączenie OK\n" >&3
sleep 1
printf "Zamykanie usługi\n" >&3
sleep 1

exec 3>&-
wait "$READER_PID" 2>/dev/null