#include "wifey.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <asm/types.h>
#include <sys/socket.h>
#include <linux/netlink.h>
#include <linux/nl80211.h>

extern struct netlink_message *nl_parse_nlmsg_reply(byte *nl_buf, size_t len)
{
        struct netlink_message *reply;

        memcpy(reply -> nlhdr, nlbuf, sizeof(struct nlmsghdr));
        memcpy(reply -> genlhdr, nlbuf + sizeof(struct nlmsghdr), sizeof(struct genlmsghdr));
        //walk received attributes
        for (int i = 0, p = sizeof(struct nlmsghdr) + sizeof(struct nlmsghdr); i < len; i++) {
                if (n == i) {
                        temp = realloc(nlm_res.nl_tlv, (n *= 2));
                        reply -> nl_tlv = temp;
                }
                memcpy(reply -> nl_tlv -> attr.len, nl_buf[p], sizeof(reply -> nl_tlv -> attr.len));
                p += sizeof(reply -> nl_tlv -> attr.len);
                memcpy(reply -> nl_tlv -> attr.type, nl_buf[p], sizeof(reply -> nl_tlv -> attr.type));
                p += sizeof(reply -> nl_tlv -> attr.type);
                reply -> nl_tlv -> value = malloc(sizeof(byte) * (reply -> nl_tlv -> attr.len - sizeof(reply -> nl_tlv -> attr.type)));
                memcpy(reply -> nl_tlv -> value, nl_buf[p], reply -> nl_tlv -> attr.len);
        }
}

byte *nl_get_fam_id(char *fam)
{
        struct netlink_message nlm, *nlm_reply;
        struct nlattr attr;
        int nlsock, n;
        byte res[65530];

        nlm.nlhdr.nlmsg_type = GENL_ID_CTRL;
        nlm.lhdr.nlmsg_flags = NLM_F_REQUEST | NLM_F_ACK;
        nlm.nlhdr.nlmsg_seq = 1;
        nlm.nlhdr.nlmsg_pid = 0;
        nlm.genlhdr.cmd = CTRL_CMD_GETFAMILY;
        nlm.genlhdr.version = 1;
        nlm.genlhdr.reserved = 0;
        attr.nla_len = sizeof(word) * 2 + strlen(fam) + 1;
        attr.nla_type = CTRL_ATTR_FAMILY_NAME;
        nlm.nl_tlv -> attr = &attr;
        nlm.nl_tlv -> value = (byte *) fam;
        nlm.nlhdr.nlmsg_len = sizeof(struct nlmsghdr) + sizeof(struct genlmsghdr) + attr.nla_len;
        if ((nlsock = socket(AF_NETLINK, SOCK_RAW, NETLINK_GENERIC)) == -1) {
                fprintf(stderr, "%s\n", ptools_handle_error(COMMON_SOCKET_ERR, NULL, NULL));
                return NULL;
        }
        if (send(nlsock, &nlm, nlm.nlhdr.nlmsg_len, 0) == -1) {
                fprintf(stderr, "%s\n", ptools_handle_error(COMMON_SEND_ERR, NULL, NULL));
                return NULL;
        }
        if (recv(nlsock, res, sizeof(res), 0) == -1) {
                fprintf(stderr, "%s\n", ptools_handle_error(COMMON_RECV_ERR, NULL, NULL));
                return NULL;
        }
        nlm_reply = nl_parse_nlmsg_reply(res);
}
