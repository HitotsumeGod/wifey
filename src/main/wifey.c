#include <stdlib.h>
#include <pcap.h>
#include "wifey.h"

#define BUFFER_TIMEOUT 10

struct wiferror *globl_wiferror;

void wifey_pcap_handler(byte *user, const struct pcap_pkthdr *header, const byte *bytes);

void wifey_pcap_handler(byte *u, const struct pcap_pkthdr *hdr, const byte *daten)
{
	struct wiferror *type;
	union wifey_frame frame;
	FILE *out;

	out = (FILE *) u;
	type = wifey_process_frame(daten, &frame);
	switch (type -> errcode) {
	case WIFERR_MANAGEMENT:
		globl_wiferror = wifey_print_management_frame(frame.mf, out);
		break;
	case WIFERR_CONTROL:
		globl_wiferror = wifey_print_control_frame(frame.cf, out);
		break;
	case WIFERR_DATA:
		globl_wiferror = wifey_print_data_frame(frame.df, out);
		break;
	default:
		globl_wiferror = type;
		return;
	}	
}

extern struct wiferror *wifey_process_frame(byte *frame, union wifey_frame *buf)
{
	struct wiferror *err;
	struct _80211_frame_control *fc;
	union wifey_frame fr;

	err = malloc(sizeof(struct wiferror));
	if (!frame || !buf) {
		err -> errcode = WIFERR_BAD_ARGS;
		err -> next = NULL;
		return err;
	}
	fc = (struct _80211_frame_control *) frame;
	fr = *buf;
	switch (fc -> type) {
	case 0:
		fr.mf = (struct _80211_management_frame *) frame;
		err -> errcode = WIFERR_MANAGEMENT;
		break;
	case 1:
		fr.cf = (struct _80211_control_frame *) frame;
		err -> errcode = WIFERR_CONTROL;
		break;
	case 2:
		fr.df = (struct _80211_data_frame *) frame;
		err -> errcode = WIFERR_DATA;
		break;
	default:
		err -> errcode = WIFERR_BAD_FC_TYPE;
		err -> next = NULL;
		return err;
	}
	err -> next = NULL;
	return err;
}

extern struct wiferror *wifey_print_management_frame(struct _80211_management_frame *frame, FILE *out)
{
	struct wiferror *err;

	err = malloc(sizeof(struct wiferror));
	if (!frame) {
		err -> errcode = WIFERR_MALLOC;
		err -> next = NULL;
		return err;
	}
	fprintf(out, "   802.11 Frame Begin\n");
	fprintf(out, "   ------------------\n");
	fprintf(out, "   Frame Control ->\n");
	fprintf(out, "      Version :");
	return err;
}

extern struct wiferror *wifey_sniff_network(char *dev, int secs, int lim, FILE *out)
{
	struct wiferror *err;
	pcap_t *handle;
	char errbuf[PCAP_ERRBUF_SIZE];

	err = malloc(sizeof(struct wiferror));
	if (!dev || !out) {
		err -> errcode = WIFERR_BAD_ARGS;
		err -> next = NULL;
		return err;
	}
	if ((handle = pcap_create(dev, errbuf)) == NULL) {
		err -> errcode = WIFERR_PCAP_ERROR;
		err -> next = NULL;
		return err;
	}
	if (pcap_set_timeout(handle, BUFFER_TIMEOUT) == PCAP_ERROR_ACTIVATED) {
		err -> errcode = WIFERR_PCAP_ERROR_ACTIVATED;
		err -> next = NULL;
		return err;
	}
	switch (pcap_can_set_rfmon(handle)) {
	case 0:
		err -> errcode = WIFERR_BAD_DEV;
		err -> next = NULL;
		return err;
	case 1:
		break;
	default:
		err -> errcode = WIFERR_PCAP_ERROR;
		err -> next = NULL;
		return err;
	}
	if (pcap_set_rfmon(handle, 1) == PCAP_ERROR_ACTIVATED) {
		err -> errcode = WIFERR_PCAP_ERROR_ACTIVATED;
		err -> next = NULL;
		return err;
	}
	switch (pcap_activate(handle)) {
	case 0:
		break;
	case PCAP_WARNING_PROMISC_NOTSUP:
		pcap_close(handle);
		err -> errcode = WIFERR_PCAP_WARNING_PROMISC_NOTSUP;
		err -> next = NULL;
		return err;
	case PCAP_WARNING_TSTAMP_TYPE_NOTSUP:
		pcap_close(handle);
		err -> errcode = WIFERR_PCAP_WARNING_TSTAMP_TYPE_NOTSUP;
		err -> next = NULL;
		return err;
	case PCAP_WARNING:
		pcap_close(handle);
		err -> errcode = WIFERR_PCAP_WARNING;
		err -> next = NULL;
		return err;
	case PCAP_ERROR_ACTIVATED:
		pcap_close(handle);
		err -> errcode = WIFERR_PCAP_ERROR_ACTIVATED;
		err -> next = NULL;
		return err;
	case PCAP_ERROR_NO_SUCH_DEVICE:
		pcap_close(handle);
		err -> errcode = WIFERR_PCAP_ERROR_NO_SUCH_DEVICE;
		err -> next = NULL;
		return err;
	case PCAP_ERROR_PERM_DENIED:
		pcap_close(handle);
		err -> errcode = WIFERR_PCAP_ERROR_PERM_DENIED;
		err -> next = NULL;
		return err; 
	case PCAP_ERROR_PROMISC_PERM_DENIED:
		pcap_close(handle);
		err -> errcode = WIFERR_PCAP_ERROR_PROMISC_PERM_DENIED;
		err -> next = NULL;
		return err;
	case PCAP_ERROR_RFMON_NOTSUP:
		pcap_close(handle);
		err -> errcode = WIFERR_PCAP_ERROR_RFMON_NOTSUP;
		err -> next = NULL;
		return err;
	case PCAP_ERROR_IFACE_NOT_UP:
		pcap_close(handle);
		err -> errcode = WIFERR_PCAP_ERROR_IFACE_NOT_UP;
		err -> next = NULL;
		return err;
	/*case PCAP_ERROR_CAPTURE_NOTSUP:
		pcap_close(handle);
		err -> errcode = WIFERR_PCAP_ERROR_CAPTURE_NOTSUP;
		err -> next = NULL;
		return err;*/
	case PCAP_ERROR:
		pcap_close(handle);
		err -> errcode = WIFERR_PCAP_ERROR;
		err -> next = NULL;
		return err;
	default:
		pcap_close(handle);
		err -> errcode = IDFK;
		err -> next = NULL;
		return err;
	}
	switch (pcap_loop(handle, lim, wifey_pcap_handler, (byte *) out)) {
	case 0:
		break;
	case PCAP_ERROR_BREAK:
		pcap_close(handle);
		err -> errcode = WIFERR_PCAP_ERROR_BREAK;
		err -> next = NULL;
		return err;
	case PCAP_ERROR_NOT_ACTIVATED:
		pcap_close(handle);
		err -> errcode = WIFERR_PCAP_ERROR_NOT_ACTIVATED;
		err -> next = NULL;
		return err;
	case PCAP_ERROR:
		pcap_close(handle);
		err -> errcode = WIFERR_PCAP_ERROR;
		err -> next = NULL;
		return err;
	default:
		pcap_close(handle);
		err -> errcode = IDFK;
		err -> next = NULL;
		return err;
	}
	pcap_close(handle);
	err -> errcode = WIFERR_SUCCESS;
	err -> next = NULL;
	return err;
}
