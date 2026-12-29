
aja() {
    echo "\$ $1"
    eval "$1" || echo "[paluuarvo $?]"
    echo
}

echo "=== Kolme tapaa käynnistää ohjelma ==="
aja "cat input.txt"
aja "./reverse input.txt"
aja "./reverse input.txt output.txt"
aja "cat output.txt"
aja "printf 'yksi\nkaksi\nkolme\n' | ./reverse"

echo "=== Virhetilanteet ==="
aja "./reverse input.txt input.txt"
aja "./reverse input.txt ./input.txt"
aja "./reverse puuttuu.txt"
aja "./reverse input.txt /puuttuu/output.txt"
aja "./reverse a.txt b.txt c.txt"

echo "=== Pitkä rivi, pitkä tiedosto ja muistin loppuminen ==="
head -c 10000000 /dev/zero | tr '\0' 'a' > pitka_rivi.txt
seq 1000000 > pitka_tiedosto.txt
aja "./reverse pitka_rivi.txt | wc -c"
aja "./reverse pitka_tiedosto.txt | head -3"
aja "(ulimit -v 20000; ./reverse pitka_tiedosto.txt)"

rm -f output.txt pitka_rivi.txt pitka_tiedosto.txt
