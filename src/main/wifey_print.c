#include <stdlib.h>
#include "wifey.h"

struct wiferror *wifey_print_management_frame(struct _80211_management_frame *frame, FILE *out)
{
	struct wiferror *err;

	err = malloc(sizeof(struct wiferror));
	fprintf(out, "I'm a management frame!\n");
	return err;
}

struct wiferror *wifey_print_control_frame(struct _80211_control_frame *frame, FILE *out)
{
	struct wiferror *err;

	err = malloc(sizeof(struct wiferror));
	fprintf(out, "I'm a control frame!\n");
	return err;
}

struct wiferror *wifey_print_data_frame(struct _80211_data_frame *frame, FILE *out)
{
	struct wiferror *err;

	err = malloc(sizeof(struct wiferror));
	fprintf(out, "I'm a data frame!\n");
	return err;
}