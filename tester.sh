#!/bin/bash

# Upewnij się, że program jest skompilowany
make re

# Uruchom serwer w tle (znak & na końcu to robi)
./server &

# Zapisz PID serwera (zmienna $! przechowuje PID ostatniego procesu w tle)
SERVER_PID=$!
echo "Uruchomiono serwer z PID: $SERVER_PID"

# Daj serwerowi chwilę na start
sleep 1

echo "--------------------------------"
echo "--- TEST 1: Błędy argumentów ---"
echo "--------------------------------"
./client
./client $SERVER_PID
./client "zle_pid" "wiadomosc"

echo ""
echo "--------------------------------"
echo "--- TEST 2: Poprawne wiadomości ---"
echo "--------------------------------"
./client $SERVER_PID "Test numer 1"
./client $SERVER_PID "Test numer 2: !@#$%^&*()"
# Bardzo długa wiadomość (generujemy 2000 liter A)
LONG_MSG=$(python3 -c 'print("A" * 2000)')
echo "Wysyłanie bardzo długiej wiadomości..."
./client $SERVER_PID "$LONG_MSG"

echo ""
echo "--------------------------------"
echo "--- Sprzątanie ---"
echo "--------------------------------"
# Zabij serwer
kill $SERVER_PID
echo "Serwer wyłączony."
