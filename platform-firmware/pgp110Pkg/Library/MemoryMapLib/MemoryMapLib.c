#include <Library/MemoryMapLib.h>

STATIC
EFI_MEMORY_REGION_DESCRIPTOR
gMemoryDescriptor[] = {

  // ===== PGP110（一加 Ace Pro / SM8475）运行时保留区 =====
  // 来源：本机 /sys/firmware/fdt 的 reserved-memory，逐项照抄，地址与 K60 完全不同
  {"hyp_region", 0x80000000, 0x00600000, AddMem, MEM_RES  , SYS_MEM_CAP, Reserv , WRITE_BACK_XN},
  {"xbl_dtlog_region", 0x80600000, 0x00040000, AddMem, MEM_RES  , SYS_MEM_CAP, Reserv , WRITE_BACK_XN},
  {"xbl_ramdump_region", 0x80640000, 0x001C0000, AddMem, MEM_RES  , SYS_MEM_CAP, Reserv , WRITE_BACK_XN},
  {"aop_image_region", 0x80800000, 0x00060000, AddMem, MEM_RES  , SYS_MEM_CAP, Reserv , WRITE_BACK_XN},
  {"aop_cmd_db_region", 0x80860000, 0x00020000, AddMem, MEM_RES  , SYS_MEM_CAP, Reserv , WRITE_BACK_XN},
  {"aop_config_region", 0x80880000, 0x00020000, AddMem, MEM_RES  , SYS_MEM_CAP, Reserv , WRITE_BACK_XN},
  {"tme_crash_dump_region", 0x808A0000, 0x00040000, AddMem, MEM_RES  , SYS_MEM_CAP, Reserv , WRITE_BACK_XN},
  {"tme_log_region", 0x808E0000, 0x00004000, AddMem, MEM_RES  , SYS_MEM_CAP, Reserv , WRITE_BACK_XN},
  {"uefi_log_region", 0x808E4000, 0x00010000, AddMem, MEM_RES  , SYS_MEM_CAP, Reserv , WRITE_BACK_XN},
  {"smem_region", 0x80900000, 0x00200000, AddMem, MEM_RES  , SYS_MEM_CAP, Reserv , WRITE_BACK_XN},
  {"cpucp_fw_region", 0x80B00000, 0x00100000, AddMem, MEM_RES  , SYS_MEM_CAP, Reserv , WRITE_BACK_XN},
  {"cdsp_secure_heap_region", 0x80C00000, 0x00100000, AddMem, MEM_RES  , SYS_MEM_CAP, Reserv , WRITE_BACK_XN},
  {"adsp_region", 0x85700000, 0x02800000, AddMem, MEM_RES  , SYS_MEM_CAP, Reserv , WRITE_BACK_XN},
  {"slpi_region", 0x87F00000, 0x01A00000, AddMem, MEM_RES  , SYS_MEM_CAP, Reserv , WRITE_BACK_XN},
  {"cdsp_region", 0x89900000, 0x02000000, AddMem, MEM_RES  , SYS_MEM_CAP, Reserv , WRITE_BACK_XN},
  {"ipa_fw_region", 0x8B900000, 0x00010000, AddMem, MEM_RES  , SYS_MEM_CAP, Reserv , WRITE_BACK_XN},
  {"ipa_gsi_region", 0x8B910000, 0x0000A000, AddMem, MEM_RES  , SYS_MEM_CAP, Reserv , WRITE_BACK_XN},
  {"gpu_microcode_region", 0x8B91A000, 0x00002000, AddMem, MEM_RES  , SYS_MEM_CAP, Reserv , WRITE_BACK_XN},
  {"spss_region_region", 0x8BA00000, 0x00180000, AddMem, MEM_RES  , SYS_MEM_CAP, Reserv , WRITE_BACK_XN},
  {"spu_tz_shared_mem", 0x8BB80000, 0x00060000, AddMem, MEM_RES  , SYS_MEM_CAP, Reserv , WRITE_BACK_XN},
  {"spu_modem_shared_mem", 0x8BBE0000, 0x00020000, AddMem, MEM_RES  , SYS_MEM_CAP, Reserv , WRITE_BACK_XN},
  {"mpss_region", 0x8BC00000, 0x13200000, AddMem, MEM_RES  , SYS_MEM_CAP, Reserv , WRITE_BACK_XN},
  {"cvp_region", 0x9EE00000, 0x00700000, AddMem, MEM_RES  , SYS_MEM_CAP, Reserv , WRITE_BACK_XN},
  {"camera_region", 0x9F500000, 0x00800000, AddMem, MEM_RES  , SYS_MEM_CAP, Reserv , WRITE_BACK_XN},
  {"video_region", 0x9FD00000, 0x00700000, AddMem, MEM_RES  , SYS_MEM_CAP, Reserv , WRITE_BACK_XN},
  {"xbl_sc_region", 0xA6E00000, 0x00040000, AddMem, MEM_RES  , SYS_MEM_CAP, Reserv , WRITE_BACK_XN},
  {"global_sync_region", 0xA6F00000, 0x00100000, AddMem, MEM_RES  , SYS_MEM_CAP, Reserv , WRITE_BACK_XN},
  {"splash_region", 0xB8000000, 0x02B00000, AddMem, MEM_RES  , SYS_MEM_CAP, Reserv , WRITE_BACK_XN},
  {"cpusys_vm_region", 0xE0600000, 0x00400000, AddMem, MEM_RES  , SYS_MEM_CAP, Reserv , WRITE_BACK_XN},
  {"hyp_reserved_region", 0xE0A00000, 0x00100000, AddMem, MEM_RES  , SYS_MEM_CAP, Reserv , WRITE_BACK_XN},
  {"trust_ui_vm_region", 0xE0B00000, 0x04AF3000, AddMem, MEM_RES  , SYS_MEM_CAP, Reserv , WRITE_BACK_XN},
  {"trust_ui_vm_qrtr", 0xE55F3000, 0x00009000, AddMem, MEM_RES  , SYS_MEM_CAP, Reserv , WRITE_BACK_XN},
  {"trust_ui_vm_vblk0_ring", 0xE55FC000, 0x00004000, AddMem, MEM_RES  , SYS_MEM_CAP, Reserv , WRITE_BACK_XN},
  {"trust_ui_vm_swiotlb", 0xE5600000, 0x00100000, AddMem, MEM_RES  , SYS_MEM_CAP, Reserv , WRITE_BACK_XN},
  {"tz_stat_region", 0xE8800000, 0x00100000, AddMem, MEM_RES  , SYS_MEM_CAP, Reserv , WRITE_BACK_XN},
  {"tags_region", 0xE8900000, 0x01200000, AddMem, MEM_RES  , SYS_MEM_CAP, Reserv , WRITE_BACK_XN},
  {"qtee_region", 0xE9B00000, 0x00500000, AddMem, MEM_RES  , SYS_MEM_CAP, Reserv , WRITE_BACK_XN},
  // 内核与 XNUP payload 落在 0x10000000 起（bootloader 把 kernel 放 0x10008000）
  {"Kernel/Payload", 0x10000000, 0x04000000, AddMem, SYS_MEM  , SYS_MEM_CAP, Reserv , WRITE_BACK_XN},
  // ---- UEFI 系统区（K60 布局）----
  {"UEFI FD",            0xA7400000, 0x00300000, AddMem, SYS_MEM  , SYS_MEM_CAP, BsData , WRITE_BACK},
  {"FD Reserved",   0xA7700000, 0x00200000, AddMem, SYS_MEM  , SYS_MEM_CAP, BsData , WRITE_BACK},
  {"PMIC ARB SPMI",      0x0C400000, 0x2800000, AddDev, MMAP_IO  , UNCACHEABLE, MmIO   , UNCACHED_UNBUFFERED_XN},
  {"CPU Vectors",      0xA7900000, 0x00001000, AddMem, SYS_MEM  , SYS_MEM_CAP, BsData , WRITE_BACK},
  {"Info Blk",           0xA7901000, 0x00001000, AddMem, SYS_MEM  , SYS_MEM_CAP, RtData , WRITE_BACK_XN},
  {"MMU PageTables",     0xA7902000, 0x00003000, AddMem, SYS_MEM  , SYS_MEM_CAP, BsData , WRITE_BACK_XN},
  {"Log Buffer",         0xA7905000, 0x00008000, AddMem, SYS_MEM  , SYS_MEM_CAP, RtData , WRITE_BACK_XN},
  {"UEFI Stack",         0xA790D000, 0x00040000, AddMem, SYS_MEM  , SYS_MEM_CAP, BsData , WRITE_BACK_XN},
  {"SEC Heap",           0xA794D000, 0x0008C000, AddMem, SYS_MEM  , SYS_MEM_CAP, BsData , WRITE_BACK_XN},
  {"Sched Heap",         0xA79D9000, 0x00400000, AddMem, SYS_MEM  , SYS_MEM_CAP, BsData , WRITE_BACK_XN},
  {"FV Region",          0xA7DD9000, 0x00400000, AddMem, SYS_MEM  , SYS_MEM_CAP, BsData , WRITE_BACK_XN},
  {"UEFI RESV",          0xA81D9000, 0x00127000, AddMem, SYS_MEM  , SYS_MEM_CAP, BsData , WRITE_BACK_XN},
  // 开发候选：避开本机 Android 运行时记录的 0xD5C00000 之后保留区。
  // 启动链对这些区域的真实所有权尚未验证，不得用于设备启动。
  {"DXE Heap",           0xC7000000, 0x0EC00000, AddMem, SYS_MEM  , SYS_MEM_CAP, Conv   , WRITE_BACK_XN},
  // 本机 FDT：0x980000000 起有 8 GiB 连续 DRAM（0x980000000-0xB80000000），故候选区放这里。
  // 真实 UEFI 内存图、动态保留区和分配行为必须在设备测试前核实。
  {"XNU Candidate",      0x980000000, 0x1F0000000, AddMem, SYS_MEM, SYS_MEM_CAP, Conv, WRITE_BACK_XN},

  // Other Memory Regions
  {"IMEM Base",          0x14680000, 0x0002A000, NoHob , MMAP_IO  , INITIALIZED, Conv   , NS_DEVICE},
  {"IMEM Cookie Base",   0x146AA000, 0x00016000, AddDev, MMAP_IO  , INITIALIZED, Conv   , NS_DEVICE},

  // Register Regions（SM8475 与 pgp110 同 SoC，寄存器布局相同）
  {"IPC_ROUTER_TOP",     0x00400000, 0x00100000, AddDev, MMAP_IO  , UNCACHEABLE, MmIO   , NS_DEVICE},
  {"SECURITY CONTROL",   0x00780000, 0x00007000, AddDev, MMAP_IO  , UNCACHEABLE, MmIO   , NS_DEVICE},
  {"QUP",                0x00800000, 0x00300000, AddDev, MMAP_IO  , UNCACHEABLE, MmIO   , NS_DEVICE},
  {"PRNG_CFG_PRNG",      0x010C0000, 0x0000C000, AddDev, MMAP_IO  , UNCACHEABLE, MmIO   , NS_DEVICE},
  {"CRYPTO0 CRYPTO",     0x01DC0000, 0x00040000, AddDev, MMAP_IO  , UNCACHEABLE, MmIO   , NS_DEVICE},
  {"TCSR_TCSR_REGS",     0x01FC0000, 0x00030000, AddDev, MMAP_IO  , UNCACHEABLE, MmIO   , NS_DEVICE},
  {"PERIPH_SS",          0x08800000, 0x00100000, AddDev, MMAP_IO  , UNCACHEABLE, MmIO   , NS_DEVICE},
  {"USB",                0x0A600000, 0x00200000, AddDev, MMAP_IO  , UNCACHEABLE, MmIO   , NS_DEVICE},
  {"AOSS",               0x0B000000, 0x04000000, AddDev, MMAP_IO  , UNCACHEABLE, MmIO   , NS_DEVICE},
  {"TLMM",               0x0F000000, 0x01000000, AddDev, MMAP_IO  , UNCACHEABLE, MmIO   , NS_DEVICE},
  {"SMMU",               0x15000000, 0x00200000, AddDev, MMAP_IO  , UNCACHEABLE, MmIO   , NS_DEVICE},
  {"APSS_HM",            0x17000000, 0x02000000, AddDev, MMAP_IO  , UNCACHEABLE, MmIO   , NS_DEVICE},
};

VOID
GetMemoryMap (
  OUT EFI_MEMORY_REGION_DESCRIPTOR **MemoryDescriptor,
  OUT UINT8                         *MemoryDescriptorCount)
{
  // Pass Data
  *MemoryDescriptor      = gMemoryDescriptor;
  *MemoryDescriptorCount = ARRAY_SIZE (gMemoryDescriptor);
}
