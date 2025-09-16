#include "wifey_errors.h"

char *wifey_handle_error(void *spec)
{
        enum wifey_error ex;
        char *errstr;

        ex = *((enum wifey_error *) spec);
        switch (ex) {
        default:
                errstr = "wifey_handle_error() was passed an improper error enum";
        }
        return errstr;
}
