#!/bin/bash
set -eu
command -v gh >/dev/null || { echo "Installe GitHub CLI puis lance gh auth login"; exit 1; }
shopt -s nullglob
cards=(/Volumes/*/wiiu/apps)
[[ ${#cards[@]} == 1 ]] || { echo "Connecte une seule carte avec wiiu/apps"; exit 1; }
tmp=$(mktemp -d)
trap 'rm -f "$tmp/Tube-U.wuhb" "$tmp/SHA256SUMS"; rmdir "$tmp"' EXIT
cd "$tmp"
gh release download --repo Heivoli-dev/Tube-U -p Tube-U.wuhb -p SHA256SUMS
test -s Tube-U.wuhb
[[ "$(shasum -a 256 Tube-U.wuhb)" == "$(cat SHA256SUMS)" ]] || exit 1
dir="${cards[0]}/Tube-U"
mkdir -p "$dir"
file="$dir/Tube-U.wuhb"
if cmp -s Tube-U.wuhb "$file"; then echo "Deja a jour"; exit 0; fi
if [[ -f "$file" ]]; then cp "$file" "$file.bak"; fi
cp Tube-U.wuhb "$file.tmp"
cmp Tube-U.wuhb "$file.tmp"
mv "$file.tmp" "$file"
echo "Tube U installe. Ejecte la carte avant de la retirer."
