#!/usr/bin/env bash

export LC_ALL=C

if [[ $# -ne 2 ]]; then
    echo "Uso: bash cripto.sh bitcoin|ethereum CANTIDAD"
    exit 1
fi

moneda=${1,,}
cantidad=$2

if [[ $moneda != bitcoin && $moneda != ethereum ]]; then
    echo "Elige bitcoin o ethereum."
    exit 1
fi

if [[ ! $cantidad =~ ^[0-9]+([.][0-9]+)?$ ]]; then
    echo "Escribe la cantidad con punto decimal. Ejemplo: 0.025"
    exit 1
fi

par=ETHUSD
if [[ $moneda == bitcoin ]]; then par=XBTUSD; fi
url="https://api.kraken.com/0/public/Ticker?pair=$par"

anterior=""
verde=$'\033[32m'
rojo=$'\033[31m'
normal=$'\033[0m'

echo "Consultando $moneda cada 10 segundos. Pulsa Ctrl+C para salir."

while true; do
    inicio=$SECONDS

    if datos=$(curl -fsS --max-time 8 "$url") &&
       precio=$(jq -er --arg m "$moneda" \
           '.result[] | .c[0] | tonumber | select(. > 0)' <<< "$datos"); then

        total=$(awk -v p="$precio" -v c="$cantidad" \
            'BEGIN {printf "%.2f", p*c}')

        color=""
        cambio="Primera lectura"

        if [[ -n $anterior ]]; then
            cambio=$(awk -v p="$precio" -v a="$anterior" \
                'BEGIN {if (p>a) print "Subió"; else if (p<a) print "Bajó"; else print "Sin cambio"}')

            case "$cambio" in
                Subió) color=$verde ;;
                Bajó)  color=$rojo ;;
            esac
        fi

        printf '%s%s | %s: %s USD | %s unidades = %s USD | %s%s\n' \
            "$color" "$(date +%T)" "$moneda" "$precio" \
            "$cantidad" "$total" "$cambio" "$normal"

        anterior=$precio
    else
        echo "La API no entregó un precio válido. Se reintentará."
    fi

    espera=$((10 - (SECONDS - inicio)))
    if (( espera > 0 )); then sleep "$espera"; fi
done
