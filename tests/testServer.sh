#!/usr/bin/env bash
# Starts the server on a test port, sends commands, and checks the replies.
# Usage: bash tests/testServer.sh ping|commands|clients|expiry|recovery

port=7391
tempDir=$(mktemp -d)
logPath="$tempDir/test.log"
serverPid=""
numFailed=0

stopServer() {
    if [ -n "$serverPid" ]; then
        kill -9 "$serverPid" 2>/dev/null
        wait "$serverPid" 2>/dev/null
        serverPid=""
    fi
}

cleanUp() {
    stopServer
    rm -rf "$tempDir"
}
trap cleanUp EXIT

canConnect() {
    (exec 3<>"/dev/tcp/127.0.0.1/$port") 2>/dev/null
}

startServer() {
    ./miniRedis "$port" "$logPath" >"$tempDir/output.txt" 2>&1 &
    serverPid=$!
    for _ in $(seq 1 30); do
        if ! kill -0 "$serverPid" 2>/dev/null; then
            break
        fi
        if canConnect; then
            return
        fi
        sleep 0.1
    done
    echo "FAIL  could not connect to the server. It said:"
    cat "$tempDir/output.txt"
    exit 1
}

# Sends one command on a new connection and prints the reply.
send() {
    local reply=""
    exec 3<>"/dev/tcp/127.0.0.1/$port"
    printf '%s\n' "$1" >&3
    read -r -t 2 reply <&3
    exec 3>&-
    printf '%s' "$reply"
}

check() {
    local name=$1 expected=$2 actual=$3
    if [ "$expected" = "$actual" ]; then
        echo "PASS  $name"
    else
        echo "FAIL  $name (expected '$expected', got '$actual')"
        numFailed=$((numFailed + 1))
    fi
}

testPing() {
    check "PING" "PONG" "$(send 'PING')"
    check "server still works after a client leaves" "PONG" "$(send 'PING')"

    local reply=""
    exec 4<>"/dev/tcp/127.0.0.1/$port"
    printf 'PI' >&4
    sleep 0.2
    printf 'NG\n' >&4
    read -r -t 2 reply <&4
    check "command split into two pieces" "PONG" "$reply"

    local first="" second=""
    printf 'PING\nPING\n' >&4
    read -r -t 2 first <&4
    read -r -t 2 second <&4
    exec 4>&-
    check "two commands sent together" "PONG PONG" "$first $second"
}

testCommands() {
    check "GET a missing key" "(nil)" "$(send 'GET name')"
    check "SET" "OK" "$(send 'SET name Bhish')"
    check "GET" "Bhish" "$(send 'GET name')"
    check "SET replaces" "OK" "$(send 'SET name Gaudani')"
    check "GET the new value" "Gaudani" "$(send 'GET name')"
    check "DEL" "1" "$(send 'DEL name')"
    check "DEL again" "0" "$(send 'DEL name')"
    check "GET after DEL" "(nil)" "$(send 'GET name')"

    local reply
    reply=$(send 'HELLO')
    check "unknown command gives ERR" "ERR" "${reply:0:3}"
    reply=$(send 'SET onlyKey')
    check "missing value gives ERR" "ERR" "${reply:0:3}"
}

testClients() {
    # This client connects and says nothing. Others must still get answers.
    exec 5<>"/dev/tcp/127.0.0.1/$port"
    check "one quiet client does not block others" "PONG" "$(send 'PING')"
    exec 5>&-

    local pids=()
    for i in $(seq 1 20); do
        (
            for j in $(seq 1 25); do
                [ "$(send "SET c${i}k${j} v${i}n${j}")" = "OK" ] || exit 1
            done
        ) &
        pids+=($!)
    done
    local numGood=0
    for pid in "${pids[@]}"; do
        if wait "$pid"; then
            numGood=$((numGood + 1))
        fi
    done
    check "20 clients write at once" "20" "$numGood"
    check "first client's data" "v1n25" "$(send 'GET c1k25')"
    check "last client's data" "v20n25" "$(send 'GET c20k25')"
}

testExpiry() {
    check "SET with EX" "OK" "$(send 'SET otp 4821 EX 2')"
    check "GET before it expires" "4821" "$(send 'GET otp')"
    check "SET without EX" "OK" "$(send 'SET keep yes')"
    sleep 3
    check "GET after it expires" "(nil)" "$(send 'GET otp')"
    check "normal key stays" "yes" "$(send 'GET keep')"

    local reply
    reply=$(send 'SET bad value EX 0')
    check "EX 0 gives ERR" "ERR" "${reply:0:3}"
}

testRecovery() {
    send 'SET name Bhish' >/dev/null
    send 'SET city NYC' >/dev/null
    send 'SET city StonyBrook' >/dev/null
    send 'SET gone soon' >/dev/null
    send 'DEL gone' >/dev/null
    send 'SET otp 4821 EX 2' >/dev/null

    echo "      killing the server with kill -9 and restarting"
    stopServer
    sleep 3
    startServer

    check "saved key is back" "Bhish" "$(send 'GET name')"
    check "newest value is back" "StonyBrook" "$(send 'GET city')"
    check "deleted key stays deleted" "(nil)" "$(send 'GET gone')"
    check "expired key stays expired" "(nil)" "$(send 'GET otp')"
}

mode=$1
case "$mode" in
    ping|commands|clients|expiry|recovery) ;;
    *) echo "Usage: $0 ping|commands|clients|expiry|recovery"; exit 1 ;;
esac

startServer
case "$mode" in
    ping) testPing ;;
    commands) testCommands ;;
    clients) testClients ;;
    expiry) testExpiry ;;
    recovery) testRecovery ;;
esac

if [ "$numFailed" -gt 0 ]; then
    echo
    echo "$numFailed failed"
    exit 1
fi
echo
echo "All $mode tests passed"
