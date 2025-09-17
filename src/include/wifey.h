/**
 * Primary header file for the WIFEY Wi-Fi Network Sniffer.
 * 
 * WIFEY performs its backend frame sniffing and extraction via the Linux
 * nl80211 API.
 */

#ifndef __WIFEY_H__
#define __WIFEY_H__

#include "ptools.h"
#include <stddef.h>
#include <linux/netlink.h>
#include <linux/genetlink.h>
#include <linux/nl80211.h>

struct netlink_attrib {
        struct nlattr attr;
        byte *value;
};

struct netlink_message {
        struct nlmsghdr nlhdr;
        struct genlmsghdr genlhdr;
        struct netlink_attrib *nl_tlv;
};

extern struct errep *nl_parse_nlmsg_reply(byte *nlmsg, size_t length, struct netlink_message *results);
extern struct errep *nl_get_fam_id(char *family, byte *results);

#endif //__WIFEY_H__
