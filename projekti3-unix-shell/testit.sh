
aja() {
    echo "\$ $1"
    eval "$1" || echo "[paluuarvo $?]"
    echo
}

echo "=== Komennot, argumentit, uudelleenohjaus ja rinnakkaisuus ==="
aja "cat batch.txt"
aja "./wish batch.txt"

echo "=== Rinnakkaiset ohjelmat: aikaa kuluu 1 s eikä 3 s ==="
aja "cat rinnakkain.txt"
aja "time ./wish rinnakkain.txt"

echo "=== Virheilmoitukset ==="
aja "cat virheet.txt"
aja "./wish virheet.txt"
aja "./wish puuttuu.txt"
aja "./wish batch.txt batch.txt"
