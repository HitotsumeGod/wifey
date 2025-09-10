#include "wifey.h"
#include <linux/netlink.h>
#include <linux/nl80211.h>

int main(void)
{

}

byte *nl_get_fam_id(char *fam)
{
        struct nlmsghdr nlhdr;
        struct genlmsghdr genlhdr;
        struct nlattr attr;
        byte *res;

        nlhdr.nlmsg_type = GENL_ID_CTRL;
        nlhdr.nlmsg_flags = NLM_F_REQUEST | NLM_F_ACK;
        nlhdr.nlmsg_seq = 1;
        nlhdr.nlmsg_pid = 0;

}