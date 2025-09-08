#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include "ptools.h"

#define DUMPFILE "dump.pcap"

int main(int argc, char *argv[])
{
	pcap_if_t *devlist;
	pcap_dumper_t *dump;
	pcap_t *handle;
	byte *daten;
	struct pcap_pkthdr hdr;
	char errbuf[PCAP_ERRBUF_SIZE];

	if (argc != 2) {
		printf("Please supply the number of packets.\n");
		return EXIT_FAILURE;
	}
	if (pcap_init(0, errbuf) == PCAP_ERROR) {
		fprintf(stderr, "pcap_init() error : %s\n", errbuf);
		return EXIT_FAILURE;
	}
	if ((handle = pcap_create("wlan0", errbuf)) == NULL) {
		fprintf(stderr, "pcap_create() error : %s\n", errbuf);
		return EXIT_FAILURE;
	}
	if (pcap_set_timeout(handle, 50) != 0) {
		pcap_close(handle);
		fprintf(stderr, "pcap_set_timeout() error : %s\n", pcap_geterr(handle));
		return EXIT_FAILURE;
	}
	if (pcap_set_rfmon(handle, 1) != 0) {
		pcap_close(handle);
		fprintf(stderr, "pcap_set_timeout() error : %s\n", pcap_geterr(handle));
		return EXIT_FAILURE;
	}
	if (pcap_activate(handle) != 0) {
		pcap_close(handle);
		fprintf(stderr, "pcap_activate() error : %s\n", pcap_geterr(handle));
		return EXIT_FAILURE;
	}
	if ((dump = pcap_dump_open(handle, DUMPFILE)) == NULL) {
		pcap_close(handle);
		fprintf(stderr, "pcap_dump_open() error : %s\n", pcap_geterr(handle));
		return EXIT_FAILURE;
	}
	fgetc(stdin);
	if (pcap_loop(handle, atoi(argv[1]), pcap_dump, (u_char *) dump) != 0) {
		pcap_close(handle);
		fprintf(stderr, "pcap_loop() error : %s\n", pcap_geterr(handle));
		return EXIT_FAILURE;
	}
	pcap_dump_close(dump);
	pcap_close(handle);
	return EXIT_SUCCESS;
}
