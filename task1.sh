#!/bin/bash

FIFO="kolejka_danych"

# 1. Utwórz potok nazwany
mkfifo "$FIFO"

# 2. Uruchom podpowłokę w tle
(
    sleep 0
    echo "SYSTEM_OK" > "$FIFO"
) &

# 4. Odczytaj z FIFO, zamień na małe litery i wyświetl
read dane < "$FIFO"
echo "$dane" | tr 'A-Z' 'a-z'

# 5. Usuń potok
rm "$FIFO"
