#! /bin/bash

# Valores por defecto
output_file="execution_times.csv"
p=2

# Parseo de flags
while getopts "o:p:h" flag; do
  case "${flag}" in
    o) output_file=${OPTARG} ;;
    p) p=${OPTARG} ;;
    h)
      echo "Uso: $0 [-o archivo_salida] [-p hilos_procesos] <ruta-ejecutable>"
      exit 0
      ;;
    *)
      echo "Uso: $0 [-o archivo_salida] [-p hilos_procesos] <ruta-ejecutable>" >&2
      exit 1
      ;;
  esac
done
shift $((OPTIND-1))

# Verificar argumento obligatorio: ruta al ejecutable
if [ -z "$1" ]; then
  echo "Uso: $0 [-o archivo_salida] [-p hilos_procesos] <ruta-ejecutable>" >&2
  exit 1
fi

exec_path="$1"

# Si la ruta contiene '/' comprobamos el fichero; si no, buscamos en PATH
if [[ "$exec_path" == */* ]]; then
  if [ ! -x "$exec_path" ]; then
    echo "Error: '$exec_path' no existe o no es ejecutable" >&2
    exit 1
  fi
else
  if ! command -v "$exec_path" >/dev/null 2>&1; then
    echo "Error: '$exec_path' no encontrado en PATH" >&2
    exit 1
  fi
fi

# Escritura en el archivo de salida
echo "400, 800, 1600, 3200" >"$output_file"
for j in {1..10}; do
  for i in 400 800 1600 3200; do
    "$exec_path" "$i" "$p" >>"$output_file"
  done
  echo "" >>"$output_file"
done
