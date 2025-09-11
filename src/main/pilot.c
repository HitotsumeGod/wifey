#include "wifey.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <linux/netlink.h>
#include <linux/nl80211.h>

int main(void)
{

}

byte *nl_get_fam_id(char *fam)
{
        struct netlink_message nlm, res_nlm;
        struct netlink_attribs *temp;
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
        nlsock = socket(AF_NETLINK, SOCK_RAW, NETLINK_GENERIC);
        send(nlsock, &nlm, nlm.nlhdr.nlmsg_len, 0);
        recv(nlsock, res, sizeof(res), 0);
        memcpy(&nlm_res.nlhdr, res, sizeof(struct nlmsghdr));
        memcpy(&nlm_res.genlhdr, res + sizeof(struct nlmsghdr), sizeof(struct genlmsghdr));
        //walk received attributes
        for (int i = 0, p = sizeof(struct nlmsghdr) + sizeof(struct nlmsghdr); i < sizeof(res); i++) {
                if (n == i) {
                        temp = realloc(nlm_res.nl_tlv, (n *= 2));
                        nlm_res.nl_tlv = temp;
                }
                memcpy(&nlm_res.nl_tlv -> attr.len, res[p], sizeof(nlm_res.nl_tlv -> attr.len));
                p += sizeof(nlm_res.nl_tlv -> attr.len);
                memcpy(&nlm_res.nl_tlv -> attr.type, res[p], sizeof(nlm_res.nl_tlv -> attr.type));
                p += sizeof(nlm_res.nl_tlv -> attr.type);
                nlm_res.nl_tlv -> value = malloc(sizeof(byte) * (nlm_res.nl_tlv -> attr.len - sizeof(nlm_res.nl_tlv -> attr.type)));
                memcpy(nlm_res.nl_tlv -> value, res[p], nlm_res.nl_tlv -> attr.len);
        }
}
