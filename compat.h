#ifndef _COMPAT_H_
#define _COMPAT_H_

#include <linux/version.h>

/* DMA API compatibility */
#if LINUX_VERSION_CODE >= KERNEL_VERSION(5,18,0)
#include <linux/dma-mapping.h>
#define pci_set_dma_mask(pdev, mask) dma_set_mask(&(pdev)->dev, mask)
#define pci_set_consistent_dma_mask(pdev, mask) dma_set_coherent_mask(&(pdev)->dev, mask)
#define pci_alloc_consistent(pdev, size, dma_addr) dma_alloc_coherent(&(pdev)->dev, size, dma_addr, GFP_KERNEL)
#define pci_free_consistent(pdev, size, addr, dma_addr) dma_free_coherent(&(pdev)->dev, size, addr, dma_addr)
#define pci_map_single(pdev, addr, size, dir) dma_map_single(&(pdev)->dev, addr, size, dir)
#define pci_unmap_single(pdev, dma_addr, size, dir) dma_unmap_single(&(pdev)->dev, dma_addr, size, dir)
#define pci_map_page(pdev, page, offset, size, dir) dma_map_page(&(pdev)->dev, page, offset, size, dir)
#define pci_unmap_page(pdev, dma_addr, size, dir) dma_unmap_page(&(pdev)->dev, dma_addr, size, dir)
#define pci_dma_sync_single_for_cpu(pdev, dma_addr, size, dir) dma_sync_single_for_cpu(&(pdev)->dev, dma_addr, size, dir)
#define pci_dma_sync_single_for_device(pdev, dma_addr, size, dir) dma_sync_single_for_device(&(pdev)->dev, dma_addr, size, dir)
#endif

/* DMA direction compatibility */
#ifndef PCI_DMA_TODEVICE
#define PCI_DMA_TODEVICE DMA_TO_DEVICE
#define PCI_DMA_FROMDEVICE DMA_FROM_DEVICE
#define PCI_DMA_BIDIRECTIONAL DMA_BIDIRECTIONAL
#endif

/* Timer API compatibility */
#if LINUX_VERSION_CODE >= KERNEL_VERSION(4,15,0)
#define DEFINE_TIMER_COMPAT(timer, func, data) \
    static void func##_wrapper(struct timer_list *t); \
    static DEFINE_TIMER(timer, func##_wrapper); \
    static void func##_wrapper(struct timer_list *t) { \
        func((unsigned long)from_timer(data, t, timer)); \
    }

#define init_timer_compat(timer, func, data) \
    do { \
        void func##_wrapper(struct timer_list *t) { \
            func((unsigned long)from_timer(data, t, timer)); \
        } \
        timer_setup(timer, func##_wrapper, 0); \
    } while (0)
#else
#define init_timer_compat(timer, func, data) \
    do { \
        init_timer(timer); \
        (timer)->function = func; \
        (timer)->data = (unsigned long)data; \
    } while (0)
#endif

/* Network device MAC address compatibility */
#if LINUX_VERSION_CODE >= KERNEL_VERSION(5,17,0)
#define netdev_hw_addr_copy(dst, src, len) eth_hw_addr_set(dst, src)
#else
#define netdev_hw_addr_copy(dst, src, len) memcpy(dst->dev_addr, src, len)
#endif

/* SKB frag compatibility */
#if LINUX_VERSION_CODE >= KERNEL_VERSION(5,4,0)
#define skb_frag_size(frag) skb_frag_size(frag)
#define skb_frag_off(frag) skb_frag_off(frag)
#define skb_frag_page(frag) skb_frag_page(frag)
#else
#define skb_frag_size(frag) (frag)->size
#define skb_frag_off(frag) (frag)->page_offset
#define skb_frag_page(frag) (frag)->page.p
#endif

/* Network device stats compatibility */
#if LINUX_VERSION_CODE >= KERNEL_VERSION(4,11,0)
#define netdev_update_trans_start(dev) netif_trans_update(dev)
#define netdev_get_last_rx(dev) 0  /* last_rx field removed */
#define netdev_set_last_rx(dev, jiffies) do { } while (0)
#else
#define netdev_update_trans_start(dev) ((dev)->trans_start = jiffies)
#define netdev_get_last_rx(dev) ((dev)->last_rx)
#define netdev_set_last_rx(dev, jiff) ((dev)->last_rx = jiff)
#endif

/* mmiowb compatibility */
#if LINUX_VERSION_CODE >= KERNEL_VERSION(5,2,0)
#ifndef mmiowb
#define mmiowb() do { } while (0)
#endif
#endif

#endif /* _COMPAT_H_ */