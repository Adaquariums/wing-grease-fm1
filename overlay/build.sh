#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
root="$PWD"
test "$(uname -sm)" = "Linux x86_64" || { echo "Use Linux x86_64"; exit 1; }
work=$(mktemp -d "$root/build-XXXXXX")
git clone --no-checkout https://github.com/hugelton/Felucca.git "$work/Felucca"
cd "$work/Felucca"
git checkout --detach a53ecf428c29c780108fd70a31b71a32a6b5c313
git submodule update --init --recursive
test "$(git -C firmware/engines rev-parse HEAD)" = c46e0086f69bdc26df1cd144dca9e683cc4531dd
python3 "$root/apply.py" "$PWD"
export AC79_SDK="${AC79_SDK:-$HOME/fw-AC79_AIoT_SDK}"
export JIELI_TOOLCHAIN="${JIELI_TOOLCHAIN:-$HOME/.jieli/toolchain}"
if [ ! -d "$AC79_SDK" ]; then
 export AC79_SDK="$work/sdk"
 git clone --depth 1 --branch AC79NN_SDK_V1.2.1_2023-12-13 https://gitee.com/Jieli-Tech/fw-AC79_AIoT_SDK.git "$AC79_SDK"
fi
if [ ! -d "$JIELI_TOOLCHAIN" ]; then
 bash tools/get_toolchain.sh
fi
python3 -c 'import PIL,fontTools'
bash build.sh
test -s build/felucca.fwsc
cp build/felucca.fwsc "$work/Wing-Grease-02-rc1.fwsc"
cd "$work"
sha256sum Wing-Grease-02-rc1.fwsc
echo "Untested on hardware. Output in $work"
