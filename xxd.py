#!/usr/bin/env python3
import sys

def xxd_i(filename):
    with open(filename, 'rb') as f:
        data = f.read()
    basename = filename.replace('.', '_').replace('-', '_')
    print(f"unsigned char {basename}[] = {{")
    for i in range(0, len(data), 12):
        chunk = data[i:i+12]
        hex_vals = ', '.join(f'0x{b:02x}' for b in chunk)
        print(f"  {hex_vals},")
    print(f"}};")
    print(f"unsigned int {basename}_len = {len(data)};")

if __name__ == '__main__':
    xxd_i(sys.argv[1])
