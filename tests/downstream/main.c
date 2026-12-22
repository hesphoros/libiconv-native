#include <iconv.h>
#include <stdio.h>
#include <string.h>

int main(void)
{
    /* "中文" in UTF-8 -> GBK: D6 D0 CE C4 */
    char in[] = "\xE4\xB8\xAD\xE6\x96\x87";
    char out[16] = {0};
    char *pin = in, *pout = out;
    size_t inleft = strlen(in), outleft = sizeof(out);
    const unsigned char expect[] = {0xD6, 0xD0, 0xCE, 0xC4};

    iconv_t cd = iconv_open("GBK", "UTF-8");
    if (cd == (iconv_t)-1) { perror("iconv_open"); return 1; }
    if (iconv(cd, &pin, &inleft, &pout, &outleft) == (size_t)-1) { perror("iconv"); return 1; }
    iconv_close(cd);

    if ((size_t)(pout - out) != sizeof(expect) || memcmp(out, expect, sizeof(expect)) != 0) {
        fprintf(stderr, "unexpected conversion result\n");
        return 1;
    }
    printf("OK: libiconv version 0x%04x\n", _libiconv_version);
    return 0;
}
