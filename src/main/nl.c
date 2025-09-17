#include "wifey.h"
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <linux/netlink.h>
#include <linux/nl80211.h>

extern struct errep *nl_parse_nlmsg_reply(byte *nl_buf, size_t len, struct netlink_message *res)
{
        struct errep *err;
        char *fnname = "nl_parse_nlmsg_reply()";
        struct netlink_message *reply;
        struct netlink_attrib current, *temp;
        int point = 0, count = 0, lim = 2, attr_datalen = 0;

        if ((reply = malloc(sizeof(struct netlink_message))) == NULL) {
                FILL_ERREP(err, fnname, "malloc() returned NULL when allocating netlink_message");
                return err;
        }
        memcpy(&reply -> nlhdr, nl_buf, sizeof(struct nlmsghdr));
        point += sizeof(struct nlmsghdr);
        memcpy(&reply -> genlhdr, nl_buf + point, sizeof(struct genlmsghdr));
        point += sizeof(struct genlmsghdr);
        //walk received attributes
        while (1) {
                if (count == lim) {
                        temp = realloc(reply -> nl_tlv, (lim *= 2));
                        reply -> nl_tlv = temp;
                }
                current = reply -> nl_tlv[count];
                current.attr.nla_len = (*(nl_buf + point++) << 8) | (*(nl_buf + point++));
                current.attr.nla_type = (*(nl_buf + point++) << 8) | (*(nl_buf + point++));
                attr_datalen = current.attr.nla_len - sizeof(word) * 2;
                current.value = malloc(sizeof(byte) * attr_datalen);
                for (int i = 0; i < attr_datalen; i++)
                        current.value[i] = *(nl_buf + point++);
                count++;
        } 
        res = reply;
        FILL_ERREP(err, fnname, NULL);
        return err;
}

struct errep *nl_get_fam_id(char *fam, byte *res)
{
        struct errep *err;
        char *fnname = "nl_get_fam_id()";
        struct netlink_message nlm, *nlm_reply;
        struct nlattr attr;
        int nlsock, n;
        byte buf[65530];

        nlm.nlhdr.nlmsg_type = GENL_ID_CTRL;
        nlm.nlhdr.nlmsg_flags = NLM_F_REQUEST | NLM_F_ACK;
        nlm.nlhdr.nlmsg_seq = 1;
        nlm.nlhdr.nlmsg_pid = 0;
        nlm.genlhdr.cmd = CTRL_CMD_GETFAMILY;
        nlm.genlhdr.version = 1;
        nlm.genlhdr.reserved = 0;
        nlm.nl_tlv = malloc(sizeof (struct netlink_attrib));
        nlm.nl_tlv -> attr.nla_len = sizeof(word) * 2 + strlen(fam) + 1;
        nlm.nl_tlv -> attr.nla_type = CTRL_ATTR_FAMILY_NAME;
        nlm.nl_tlv -> value = (byte *) fam;
        nlm.nlhdr.nlmsg_len = sizeof(struct nlmsghdr) + sizeof(struct genlmsghdr) + attr.nla_len;
        if ((nlsock = socket(AF_NETLINK, SOCK_RAW, NETLINK_GENERIC)) == -1) {
                FILL_ERREP(err, fnname, "socket creation error when generating generic netlink socket");
                return err;
        }
        if (send(nlsock, &nlm, nlm.nlhdr.nlmsg_len, 0) == -1) {
                FILL_ERREP(err, fnname, "libc send() error when transmitting netlink message to kernel");
                return err;
        }
        if (recv(nlsock, buf, sizeof(buf), 0) == -1) {
                FILL_ERREP(err, fnname, "libc recv() error when receiving netlink message from kernel");
                return err;
        }
        err = nl_parse_nlmsg_reply(buf, 0, nlm_reply);
        FILL_ERREP(err -> next, fnname, NULL);
        return err;
}
