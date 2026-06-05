SCRIPT_DIR=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" &> /dev/null && pwd)

SOURCE_DIR="$SCRIPT_DIR/../src"

BIN_DIR="$SCRIPT_DIR/../bin"
BIN_NAME="prin_groupe_1"
BIN_PATH="$BIN_DIR/$BIN_NAME"

# Pour lancer le programme plus rapidement sans charger les gros assets
export enable_black_skyboxes=1

# Fichier out par défaut
OUT="callgrind_report.txt"

if [ ! -z "$1" ]; then
	OUT=$1
fi

echo "--- Lancement du programme --- "

# Lancement analyse perfo
valgrind --tool=callgrind --callgrind-out-file="$OUT" "$BIN_PATH"

echo
echo "--- Fin du programme --- "
echo

echo "Analyse terminée. Rapport disponible dans : $OUT"
