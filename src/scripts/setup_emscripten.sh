#!/bin/bash -eu

set +x
set -o pipefail

python3=$(which python3)

if [[ -z "$python3" ]];
then
    echo "Error: Emscripten needs python3"
    exit 1
fi

emsdk_dir=$(dirname $(realpath $0))/../sdk

if [[ ! -d "$emsdk_dir" ]];
then 

    mkdir -p "$emsdk_dir"

    pushd "$emsdk_dir"

    git clone https://github.com/emscripten-core/emsdk.git

    cd ./emsdk

    EMSDK_PYTHON="$python3" ./emsdk install latest
    EMSDK_PYTHON="$python3" ./emsdk activate latest

    echo "Emscripten SDK installed to $emsdk_dir/emsdk"

    popd
else 
    echo "Emscripten sdk installed locally activating it"
    source "$emsdk_dir/emsdk/emsdk_env.sh"
fi
