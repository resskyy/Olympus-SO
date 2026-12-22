#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/proc_fs.h>
#include <linux/seq_file.h>
#include <linux/netfilter.h>
#include <linux/netfilter_ipv4.h>
#include <linux/ip.h>

#define PROC_NAME "olympus_stats"
#define GROUP_TOKEN "Kelompok5-IK25A-005"

static unsigned long tcp_count = 0;
static unsigned long udp_count = 0;
static unsigned long icmp_count = 0;

static unsigned int pkt_hook(void *priv, struct sk_buff *skb, const struct nf_hook_state *state) {
    struct iphdr *iph;
    if (!skb) return NF_ACCEPT;

    iph = ip_hdr(skb);
    if (!iph) return NF_ACCEPT;

    if (iph->protocol == IPPROTO_TCP) tcp_count++;
    else if (iph->protocol == IPPROTO_UDP) udp_count++;
    else if (iph->protocol == IPPROTO_ICMP) icmp_count++;

    return NF_ACCEPT;
}

static struct nf_hook_ops nfho = {
    .hook = pkt_hook,
    .pf = PF_INET,
    .hooknum = NF_INET_PRE_ROUTING,
    .priority = NF_IP_PRI_FIRST,
};

static int stats_show(struct seq_file *m, void *v) {
    seq_printf(m, "=== Olympus Packet Statistics ===\n");
    seq_printf(m, "Token : %s\n", GROUP_TOKEN);
    seq_printf(m, "TCP   : %lu\n", tcp_count);
    seq_printf(m, "UDP   : %lu\n", udp_count);
    seq_printf(m, "ICMP  : %lu\n", icmp_count);
    return 0;
}

static int stats_open(struct inode *inode, struct file *file) {
    return single_open(file, stats_show, NULL);
}

static const struct proc_ops stats_fops = {
    .proc_open = stats_open,
    .proc_read = seq_read,
    .proc_lseek = seq_lseek,
    .proc_release = single_release,
};

static int __init olympus_init(void) {
    proc_create(PROC_NAME, 0, NULL, &stats_fops);
    nf_register_net_hook(&init_net, &nfho);
    printk(KERN_INFO "[olympus_pktstat] Loaded (Token: %s)\n", GROUP_TOKEN);
    return 0;
}

static void __exit olympus_exit(void) {
    nf_unregister_net_hook(&init_net, &nfho);
    remove_proc_entry(PROC_NAME, NULL);
    printk(KERN_INFO "[olympus_pktstat] Unloaded\n");
}

module_init(olympus_init);
module_exit(olympus_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Kelompok 5 - Olympus SO");
MODULE_DESCRIPTION("Modul /proc statistik paket per protokol");
