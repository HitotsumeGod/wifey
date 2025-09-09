#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include "wifey.h"

int main(int argc, char *argv[])
{
	FILE *out;

	if ((out = fopen("frame.dump", "wb")) == NULL) {
		fprintf(stderr, "%s\n", "error opening file");
		return EXIT_FAILURE;
	}
	wiferrcode err = wifey_sniff_network("wlan0", 0, 100, stdout) -> errcode;
	fclose(out);
	printf("%s\n", wifey_process_wiferror(err));
	return EXIT_SUCCESS;
}
