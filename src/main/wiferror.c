#include "wifey.h"

char *wifey_process_wiferror(wiferrcode err)
{
	char *ret;

	switch (err) {
	case WIFERR_SUCCESS:
		ret = "Function succeeded";
		break;
	case WIFERR_BAD_ARGS:
		ret = "Function was given bad arguments";
		break;
	case WIFERR_MALLOC:
		ret = "Bad dynamic memory management occured in function";
		break;
	case WIFERR_BAD_FC_TYPE:
		ret = "Function was provided a nonstandard frame control value";
		break;
	case WIFERR_BAD_DEV:
		ret = "Function was provided a bad Wi-Fi device";
		break;
	case WIFERR_MANAGEMENT:
		ret = "Processed frame was a management frame";
		break;
	case WIFERR_CONTROL:
		ret = "Processed frame was a control frame";
		break;
	case WIFERR_DATA:
		ret = "Processed frame was a data frame";
		break;
	case WIFERR_PCAP_ERROR:
		ret = "Function received an unspecified libpcap error";
		break;
	case WIFERR_PCAP_WARNING:
		ret = "Function received an unspecified libpcap warning";
		break;
	case WIFERR_PCAP_CREATE:
		ret = "libpcap failed to create a handle for a sniffing session";
		break;
	case WIFERR_PCAP_NOT_ACTIVE:
		ret = "Function attempted to call a post-activation function on a non-active libpcap handle";
		break;
	case WIFERR_PCAP_WARNING_PROMISC_NOTSUP:
		ret = "libpcap reported that promiscuous mode is not supported on the chosen capture source";
		break;
	case WIFERR_PCAP_WARNING_TSTAMP_TYPE_NOTSUP:
		ret = "libpcap reported that the timestamp previous selected is not supported on the chosen capture source";
		break;
	case WIFERR_PCAP_ERROR_BREAK:
		ret = "";
		break;
	case WIFERR_PCAP_ERROR_ACTIVATED:
		ret = "Function attempted to activate an already active libpcap handle";
		break;
	case WIFERR_PCAP_ERROR_NOT_ACTIVATED:
		ret = "";
		break;
	case WIFERR_PCAP_ERROR_NO_SUCH_DEVICE:
		ret = "Function attempted to assign a nonexistent device to a libpcap operation";
		break;
	case WIFERR_PCAP_ERROR_PERM_DENIED:
		ret = "Function attempted to open a capture source it did not have the permissions for";
		break;
	case WIFERR_PCAP_ERROR_PROMISC_PERM_DENIED:
		ret = "Function had permission to open the chosen capture source, but attempted to open it in promiscuous mode, and did not have the permissions for that";
		break;
	case WIFERR_PCAP_ERROR_RFMON_NOTSUP:
		ret = "Function attempted to set a NIC without support for monitor mode to monitor mode";
		break;
	case WIFERR_PCAP_ERROR_IFACE_NOT_UP:
		ret = "Function attempted to reference a capture source interface not yet brought up";
		break;
	case WIFERR_PCAP_ERROR_CAPTURE_NOTSUP:
		ret = "Function attempted to sniff on a device without sniffing support";
		break;
	default:
		ret = "I don't fucking know bro.";
	}
}
