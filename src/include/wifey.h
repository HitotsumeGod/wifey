/**
 * Primary header file for the WIFEY Wi-Fi Network Sniffer.
 *
 * WIFEY's packet sniffing logic is provided via the TCPDUMP Group's seminal
 * library, libpcap. All of the frame processing and frontend visuals are
 * provided by WIFEY.
 */

#ifndef __WIFEY_H__
#define __WIFEY_H__

#include <stdio.h>
#include "std/ptools.h"

typedef enum {
	WIFERR_SUCCESS,
	WIFERR_BAD_ARGS,
	WIFERR_MALLOC,
	WIFERR_BAD_FC_TYPE,
	WIFERR_BAD_DEV,
	WIFERR_MANAGEMENT,
	WIFERR_CONTROL,
	WIFERR_DATA,
	WIFERR_PCAP_ERROR,
	WIFERR_PCAP_WARNING,
	WIFERR_PCAP_CREATE,
	WIFERR_PCAP_NOT_ACTIVE,
	WIFERR_PCAP_WARNING_PROMISC_NOTSUP,
	WIFERR_PCAP_WARNING_TSTAMP_TYPE_NOTSUP,
	WIFERR_PCAP_ERROR_BREAK,
	WIFERR_PCAP_ERROR_ACTIVATED,
	WIFERR_PCAP_ERROR_NOT_ACTIVATED,
	WIFERR_PCAP_ERROR_NO_SUCH_DEVICE,
	WIFERR_PCAP_ERROR_PERM_DENIED,
	WIFERR_PCAP_ERROR_PROMISC_PERM_DENIED,
	WIFERR_PCAP_ERROR_RFMON_NOTSUP,
	WIFERR_PCAP_ERROR_IFACE_NOT_UP,
	WIFERR_PCAP_ERROR_CAPTURE_NOTSUP,
	IDFK
} wiferrcode;

struct wiferror {
	wiferrcode			errcode;
	struct wiferror			*next;
};

struct _80211_frame_control {
	byte 				protocol_version:2;
	byte 				type:2;
	byte				sub_type:2;
	byte				to_ds:1;
	byte				from_ds:1;
	byte				more_fragments:1;
	byte				retry:1;
	byte				power_management:1;
	byte				more_data:1;
	byte				protected_frame:1;
	byte				htc:1;
};

struct _80211_management_frame {
	struct _80211_frame_control	fc;

};

struct _80211_control_frame {

};

struct _80211_data_frame {

};

union wifey_frame {
	struct _80211_management_frame 	*mf;
	struct _80211_control_frame 	*cf;
	struct _80211_data_frame	*df;
};

/**
 * Provides a means of returning error information from within a pcap_loop()
 * callback function.
 */
extern struct wiferror *globl_wiferror;

/**
 * Produce a human-readable version of a wiferrcode.
 *
 * @param error_code the wiferrcode to process
 * @return a human-readable representation of the passed error code
 */
extern char *wifey_process_wiferror(wiferrcode *error_code);

/**
 * Perform a network sniffing session and produce the results.
 *
 * @param device a string containing the name of the Wi-Fi device to sniff from
 * @param duration the number of seconds to sniff for, with -1 representing
 * infinity
 * @param max_packets the maximum number of frames to read, with -1
 * representing no maximum
 * @param out the output stream for the produced data; can be a file on disk
 * or I/O stream such as stdout
 * @return a wiferror linked list for debugging
 */
extern struct wiferror *wifey_sniff_network(char *device, int duration, int max_frames, FILE *out);

/**
 * Processes an unorganized 802.11 frame into a wifey_frame union.
 *
 * @param frame a byte array containing the frame as contiguous bytes
 * @param processed a pointer to wifey_frame to be filled with data
 * @return a wiferror linked list for debugging; if successful, the first
 * wiferror entry will contain a wiferrcode denoting the type of frame
 * detected
 */
extern struct wiferror *wifey_process_frame(byte *frame, union wifey_frame *processed);

/**
 * Print the contents of an 802.11 management frame.
 *
 * @param frame a pointer to a struct containing the management frame
 * @param out the output stream to print to
 * @return a wiferror linked list for debugging
 */
extern struct wiferror *wifey_print_management_frame(struct _80211_management_frame *frame, FILE *out);

/**
 * Print the contents of an 802.11 control frame.
 *
 * @param frame a pointer to a struct containing the control frame
 * @param out the output stream to print to
 * @return a wiferror linked list for debugging
 */
extern struct wiferror *wifey_print_control_frame(struct _80211_control_frame *frame, FILE *out);

/**
 * Print the contents of an 802.11 data frame.
 *
 * @param frame a pointer to a struct containing the data frame
 * @param out the output stream to print to
 * @return a wiferror linked list for debugging
 */
extern struct wiferror *wifey_print_data_frame(struct _80211_data_frame *frame, FILE *out);

#endif //__WIFEY_H__