#include "wifey.h"

int main(void)
{
        byte *res;

        printf("%s", ptools_format_errors(nl_get_fam_id("nl08211", res)));
        return 0;
}
