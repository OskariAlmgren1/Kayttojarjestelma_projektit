
aja() {
    echo "\$ $1"
    eval "$1" || echo "[paluuarvo $?]"
    echo
}

echo "=== my-cat ==="
aja "./my-cat file.txt"
aja "./my-cat file.txt bar.txt"
aja "./my-cat"
aja "./my-cat puuttuu.txt"

echo "=== my-grep ==="
aja "./my-grep foo bar.txt"
aja "cat bar.txt | ./my-grep skipped"
aja "./my-grep"
aja "./my-grep foo puuttuu.txt"

echo "=== my-zip ja my-unzip ==="
aja "./my-zip file.txt > file.z"
aja "od -An -tu1 file.z"
aja "./my-unzip file.z"
aja "./my-zip file.txt bar.txt > file.z"
aja "./my-unzip file.z"
aja "./my-zip"
aja "./my-unzip"

rm -f file.z
