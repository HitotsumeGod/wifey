#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include "wifey.h"

int main(int argc, char *argv[])
{
	wiferrcode err = wifey_sniff_network("wlan0", 0, 10, stdout) -> errcode;
	printf("%s\n", wifey_process_wiferror(err));
	return EXIT_SUCCESS;
}
