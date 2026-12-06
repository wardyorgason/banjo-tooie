#include <cstdio>
#include <vector>
#define XXH_INLINE_ALL
#include "xxhash.h"
int main(int argc, char** argv) {
    FILE* f = fopen(argv[1], "rb");
    if (!f) { perror("open"); return 1; }
    fseek(f, 0, SEEK_END); long n = ftell(f); fseek(f, 0, SEEK_SET);
    std::vector<unsigned char> buf(n);
    fread(buf.data(), 1, n, f); fclose(f);
    printf("size=%ld hash=%016llX\n", n, (unsigned long long)XXH3_64bits(buf.data(), buf.size()));
    printf("hdr: %02X %02X %02X %02X  name=%.20s\n", buf[0],buf[1],buf[2],buf[3], (char*)&buf[0x20]);
    return 0;
}
