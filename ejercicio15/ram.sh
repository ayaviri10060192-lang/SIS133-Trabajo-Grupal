#!/usr/bin/env bash

export LC_ALL=C

if (( EUID == 0 )) || [[ ! -t 0 ]]; then
    echo "Ejecuta el monitor desde tu terminal de usuario, sin sudo."
    exit 1
fi

registro="$(dirname -- "$0")/alerta_ram.log"
touch "$registro" || exit 1

# Proteger el monitor, la terminal que lo inició y sus procesos padres.
protegidos=" "
padre=$$
while [[ $padre =~ ^[1-9][0-9]*$ ]]; do
    protegidos+="$padre "
    padre=$(awk '/^PPid:/ {print $2}' "/proc/$padre/status" 2>/dev/null) || break
done

# El instante de inicio permite detectar si Linux reutilizó un PID.
inicio_proceso() {
    local linea
    IFS= read -r linea < "/proc/$1/stat" || return 1
    awk '{print $20}' <<< "${linea##*) }"
}

echo "Monitor de RAM activo. Pulsa Ctrl+C para salir."

while true; do
    uso=$(awk '
        /^MemTotal:/     {total=$2}
        /^MemAvailable:/ {disponible=$2; encontrado=1}
        END {
            if (!total || !encontrado) exit 1
            printf "%.4f", 100*(total-disponible)/total
        }' /proc/meminfo) || exit 1

    printf '%s | RAM usada: %.2f%%\n' "$(date +%T)" "$uso"

    if awk -v u="$uso" 'BEGIN {exit !(u > 85)}'; then
        candidato=$(ps -u "$EUID" -o pid=,rss=,comm= --sort=-rss |
            awk -v protegidos="$protegidos" '
                index(protegidos, " " $1 " ") {next}
                $3 ~ /^(systemd.*|dbus.*|sshd.*|gnome-shell|gnome-session.*|Xorg|Xwayland|kwin.*|plasmashell|pipewire.*|wireplumber|pulseaudio|bash|zsh|sh|fish|ps|awk)$/ {next}
                $2 > 0 {print; exit}
            ')

        if [[ -n $candidato ]]; then
            read -r pid memoria nombre <<< "$candidato"

            if identidad=$(inicio_proceso "$pid" 2>/dev/null); then
                printf '%s | RAM: %.2f%% | Proceso: %s | PID: %s | RSS: %s KiB\n' \
                    "$(date '+%F %T')" "$uso" "$nombre" "$pid" "$memoria" |
                    tee -a "$registro"

                if read -r -t 5 -p "¿Finalizar $nombre (PID $pid)? [s/N] " opcion &&
                   [[ $opcion == s || $opcion == S ]]; then
                    if [[ $(inicio_proceso "$pid" 2>/dev/null) == "$identidad" ]]; then
                        kill -9 "$pid" && echo "Se envió SIGKILL al PID $pid."
                    else
                        echo "El proceso ya terminó o cambió."
                    fi
                else
                    printf '\nSe conserva el proceso.\n'
                fi
            fi
        else
            echo "No se encontró un proceso de usuario elegible."
        fi
    fi

    sleep 5
done
