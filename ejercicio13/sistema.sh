#!/usr/bin/env bash

if [[ $# -ne 1 ]]; then
    echo "Uso: bash sistema.sh DIRECCION_IPv4"
    exit 1
fi

ip=$1

if ! python3 -c 'import ipaddress, sys; ipaddress.IPv4Address(sys.argv[1])' "$ip" 2>/dev/null; then
    echo "La dirección IPv4 no es válida: $ip"
    exit 1
fi

# Enviar una solicitud y esperar hasta tres segundos.
if ! respuesta=$(LC_ALL=C ping -4 -n -c 1 -W 3 "$ip" 2>/dev/null); then
    echo "IP: $ip | Sin respuesta al ping. Sistema indeterminado."
    exit 1
fi

if [[ $respuesta =~ ttl=([0-9]+) ]]; then
    ttl=${BASH_REMATCH[1]}
else
    echo "Se recibió una respuesta, pero no se pudo leer el TTL."
    exit 1
fi

# El TTL disminuye al pasar por routers. La identificación es aproximada.
if (( ttl >= 33 && ttl <= 64 )); then
    sistema="Compatible con Linux o Unix"
elif (( ttl >= 97 && ttl <= 128 )); then
    sistema="Compatible con Windows"
else
    sistema="Indeterminado"
fi

printf 'Dirección IP: %s\nTTL recibido: %s\nSistema estimado: %s\n' \
    "$ip" "$ttl" "$sistema"
