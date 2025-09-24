# Intel e1000gbe Ethernet Driver for Linux Kernel 6.6

A modernized version of the Intel e1000gbe Gigabit Ethernet driver, ported from Linux kernel 3.9 to 6.6 for use with OpenWrt on embedded systems.

## Project Background

This driver was specifically needed to run **OpenWrt on a ReadyNAS NVX** system that uses Intel e1000gbe Gigabit Ethernet controllers with Marvell 88E1116R PHYs. The original Intel driver from 2009 (Security.L.1.0.3-98) was only compatible with Linux kernel 3.9, requiring a complete port to work with modern kernel 6.6.

### Why This Port Was Necessary

- **Hardware Requirements**: ReadyNAS NVX systems use specialized Intel e1000gbe controllers with OEM PHY configurations
- **Kernel Compatibility Gap**: 13-year gap between original driver (3.9) and target kernel (6.6)
- **OpenWrt Integration**: Needed for custom OpenWrt builds on x86 embedded NAS hardware
- **PHY Support**: Added support for Marvell 88E1116R PHYs not present in standard Intel drivers

## Features

- ✅ **Linux Kernel 6.6 Support**: Fully ported and compatible
- ✅ **Marvell 88E1116R PHY Support**: Complete implementation for OEM PHY configurations
- ✅ **Multi-Port Support**: Handles multiple Gigabit Ethernet interfaces
- ✅ **Auto-Negotiation**: Full 10/100/1000 Mbps speed negotiation
- ✅ **MDIO Communication**: Robust PHY management via GCU (Global Configuration Unit)
- ✅ **OpenWrt Compatible**: Cross-compiles with OpenWrt toolchain
- ✅ **Comprehensive Debug**: Enhanced debugging for troubleshooting

## Hardware Compatibility

### Supported Controllers
- Intel e1000gbe Gigabit Ethernet Controllers (icp_xxxx family)
- Specifically designed for embedded/OEM implementations

### Supported PHYs
- **Marvell 88E1116R** (Primary target - ID: 0x01410E40)
- Intel M88E1000 series (Legacy support)
- Intel M88E1141 series (Legacy support)

### Tested Hardware
- **ReadyNAS NVX** systems with multiple Gigabit ports
- Intel icp_xxxx MAC controllers with external MDIO PHY management


