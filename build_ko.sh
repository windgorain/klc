#!/bin/bash

ARCH=$(uname -m)

if [[ "$ARCH" == "x86_64" ]]; then
    cp bin/arch/klctool-x64 bin/klctool
elif [[ "$ARCH" == "aarch64" ]] || [[ "$ARCH" == "arm64" ]]; then
    cp bin/arch/klctool-arm64 bin/klctool
elif [[ "$ARCH" == "armv7l" ]] || [[ "$ARCH" == "armv6l" ]]; then
    cp bin/arch/klctool-arm32 bin/klctool
else
    echo "暂不支持CPU: $ARCH"
    exit;
fi

cd src_linux/klc/ko/
make || exit 1
cp *.ko ../../../bin/
cd - > /dev/null

echo "install klctool to /usr/local/bin"
sudo cp bin/klctool /usr/local/bin/

