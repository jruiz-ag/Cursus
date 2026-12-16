#!/bin/bash

BIN="./codexion"
LOG="/tmp/codexion_test.log"
PASS=0
FAIL=0

make re > /dev/null || { echo "Error de compilación"; exit 1; }

ok() { echo -e "\033[32m[OK]\033[0m $1"; ((PASS++)); }
ko() { echo -e "\033[31m[FAIL]\033[0m $1"; ((FAIL++)); }

# Audita formato, ausencia de líneas mezcladas y silencio tras burned out
audit_log() {
	local file="$1"
	awk '
	BEGIN { died = 0; bad = 0 }
	{
		if (died == 1) { bad = 1; exit }
		if ($0 !~ /^[0-9]+ [0-9]+ (has taken a dongle|is compiling|is debugging|is refactoring|burned out)$/) {
			bad = 2; exit
		}
		if ($0 ~ /burned out$/) died = 1
	}
	END { exit bad }
	' "$file"
}

echo "=== 1. BATERÍA DE ENTRADAS INVÁLIDAS ==="
BAD_ARGS=(
	""
	"4 400 100 100 100 3 0"
	"4 400 100 100 100 3 0 edf extra"
	"0 400 100 100 100 3 0 edf"
	"-5 400 100 100 100 3 0 edf"
	"4 0 100 100 100 3 0 edf"
	"4 400 -10 100 100 3 0 edf"
	"4 400 100 100 100 0 0 edf"
	"4 400 100 100 100 3 -1 edf"
	"4 400 100 100 100 3 0 roundrobin"
	"4 400 100 100 100 3 0 EDF"
	"4 999999999999 100 100 100 3 0 edf"
	"4 400 10a 100 100 3 0 fifo"
)

for args in "${BAD_ARGS[@]}"; do
	timeout 2s $BIN $args > /dev/null 2>&1
	RET=$?
	if [ $RET -ne 0 ] && [ $RET -lt 256 ]; then
		ok "Rechazado correctamente: '$args' (exit $RET)"
	else
		ko "Fallo o crash con entrada inválida: '$args' (exit $RET)"
	fi
done

echo -e "\n=== 2. CASOS LÍMITE Y PRECISIÓN DE BURNOUT (<= 10 ms) ==="

# 1 solo coder: debe coger 1 dongle y morir entre 200ms y 210ms
timeout 3s $BIN 1 200 50 50 50 3 0 edf > "$LOG"
DEATH_TS=$(awk '/burned out$/ {print $1}' "$LOG")
TAKEN_CNT=$(grep -c "has taken a dongle" "$LOG")
if audit_log "$LOG" && [ "$TAKEN_CNT" -eq 1 ] && [ "$DEATH_TS" -ge 200 ] && [ "$DEATH_TS" -le 210 ]; then
	ok "1 coder: 1 dongle tomado y burnout exacto a los ${DEATH_TS}ms"
else
	ko "1 coder falló (taken=$TAKEN_CNT, death=${DEATH_TS}ms)"
fi

# Cooldown > Burnout: debe morir rápido (~130ms) sin quedarse colgado esperando los 500ms de cooldown
START_MS=$(date +%s%3N)
timeout 3s $BIN 4 100 30 30 30 5 500 edf > "$LOG"
ELAPSED=$(( $(date +%s%3N) - START_MS ))
if audit_log "$LOG" && grep -q "burned out" "$LOG" && [ "$ELAPSED" -lt 350 ]; then
	ok "Cooldown > Burnout: salida rápida en ${ELAPSED}ms sin bloqueo"
else
	ko "Cooldown > Burnout tardó demasiado o falló (${ELAPSED}ms)"
fi

# Muerte en cadena con 50 hilos y cooldown alto: comprobar que el log se corta en seco tras el primer muerto
timeout 5s $BIN 50 120 50 50 50 5 200 fifo > "$LOG"
DEATH_LINES=$(grep -c "burned out" "$LOG")
if audit_log "$LOG" && [ "$DEATH_LINES" -eq 1 ]; then
	ok "50 hilos con burnout: exactamente 1 muerto y 0 logs posteriores"
else
	ko "50 hilos con burnout: líneas de muerte=$DEATH_LINES o logs posteriores"
fi

echo -e "\n=== 3. SUPERVIVENCIA EXTREMA EN EDF Y FIFO ==="

run_survival() {
	local desc="$1"
	shift
	local expected_compiles=$(( $1 * $6 ))
	timeout 15s $BIN "$@" > "$LOG"
	local ret=$?
	local compiles=$(grep -c "is compiling" "$LOG")
	local deaths=$(grep -c "burned out" "$LOG")
	if [ $ret -eq 0 ] && audit_log "$LOG" && [ "$deaths" -eq 0 ] && [ "$compiles" -ge "$expected_compiles" ]; then
		ok "$desc ($compiles compilaciones, 0 muertes)"
	else
		ko "$desc (ret=$ret, deaths=$deaths, compiles=$compiles/$expected_compiles)"
	fi
}

run_survival "2 coders ping-pong ajustado"       2 220 100 50 50 5 0 edf
run_survival "3 coders impares al límite (EDF)"   3 330 100 100 100 5 0 edf
run_survival "5 coders impares ajustados (EDF)"   5 230 60 60 60 5 0 edf
run_survival "4 coders con cooldown 80ms (EDF)"   4 450 50 50 50 5 80 edf
run_survival "51 coders impares + cooldown (EDF)" 51 500 30 30 30 4 20 edf
run_survival "100 coders estrés medio (FIFO)"     100 600 20 20 20 3 10 fifo
run_survival "100 coders estrés medio (EDF)"      100 600 20 20 20 3 10 edf
run_survival "200 coders MASIVO (EDF)"            200 1000 15 15 15 3 5 edf
run_survival "200 coders MASIVO (FIFO)"           200 1000 15 15 15 3 5 fifo

echo -e "\n=== 4. RÁFAGA DE 20 EJECUCIONES SEGUIDAS (DETECCIÓN DE DEADLOCKS INTERMITENTES) ==="
BURST_FAIL=0
for i in $(seq 1 20); do
	timeout 5s $BIN 35 350 20 20 20 4 10 edf > "$LOG"
	if [ $? -ne 0 ] || ! audit_log "$LOG" || grep -q "burned out" "$LOG"; then
		((BURST_FAIL++))
	fi
done
if [ "$BURST_FAIL" -eq 0 ]; then
	ok "20/20 ejecuciones de 35 hilos superadas sin deadlocks ni burnouts"
else
	ko "$BURST_FAIL/20 ejecuciones fallaron en la ráfaga"
fi

rm -f "$LOG"
echo -e "\nRESULTADO: $PASS pasados | $FAIL fallados"