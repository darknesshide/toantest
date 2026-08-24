/*============================================================================*/
/* Project      = AUTOSAR Renesas R23.11 RCar MCAL Components                 */
/* Module       = App_ETH_U5L_Sample.c                                        */
/* SW-VERSION   = 1.1.1                                                       */
/*============================================================================*/
/*                                  COPYRIGHT                                 */
/*============================================================================*/
/* (c) 2024, 2025 Renesas Electronics Corporation. All rights reserved.       */
/*============================================================================*/
/* Purpose:                                                                   */
/* This file contains sample application for ETH Driver Component             */
/*                                                                            */
/*============================================================================*/
/*                                                                            */
/* Unless otherwise agreed upon in writing between your company and           */
/* Renesas Electronics Corporation the following shall apply!                 */
/*                                                                            */
/* Warranty Disclaimer                                                        */
/*                                                                            */
/* There is no warranty of any kind whatsoever granted by Renesas. Any        */
/* warranty is expressly disclaimed and excluded by Renesas, either expressed */
/* or implied, including but not limited to those for non-infringement of     */
/* intellectual property, merchantability and/or fitness for the particular   */
/* purpose.                                                                   */
/*                                                                            */
/* Renesas shall not have any obligation to maintain, service or provide bug  */
/* fixes for the supplied Product(s) and/or the Application.                  */
/*                                                                            */
/* Each User is solely responsible for determining the appropriateness of     */
/* using the Product(s) and assumes all risks associated with its exercise    */
/* of rights under this Agreement, including, but not limited to the risks    */
/* and costs of program errors, compliance with applicable laws, damage to    */
/* or loss of data, programs or equipment, and unavailability or              */
/* interruption of operations.                                                */
/*                                                                            */
/* Limitation of Liability                                                    */
/*                                                                            */
/* In no event shall Renesas be liable to the User for any incidental,        */
/* consequential, indirect, or punitive damage (including but not limited     */
/* to lost profits) regardless of whether such liability is based on breach   */
/* of contract, tort, strict liability, breach of warranties, failure of      */
/* essential purpose or otherwise and even if advised of the possibility of   */
/* such damages. Renesas shall not be liable for any services or products     */
/* provided by third party vendors, developers or consultants identified or   */
/* referred to the User by Renesas in connection with the Product(s) and/or   */
/* the Application.                                                           */
/*                                                                            */
/*============================================================================*/
/* Environment:                                                               */
/*              Devices:   RCar/U5L                                           */
/*============================================================================*/

/*******************************************************************************
**                      Revision Control History                              **
*******************************************************************************/
/*
 * 1.1.1: 15/10/2025    : Update logic code to support new compiler.
 * 1.0.0: 09/04/2024    : Initial Version
 */
/******************************************************************************/

/*******************************************************************************
**                     Include Section                                        **
*******************************************************************************/
#include "App_ETH_Device_Sample.h"
/*******************************************************************************
**                            Macros                                          **
*******************************************************************************/
#define DISABLE_WRITE_KEY_CODE  (0xA5A5A500UL)
#define ENABLE_WRITE_KEY_CODE   (0xA5A5A501UL)

/*******************************************************************************
**                      Phy Initialization                                    **
*******************************************************************************/
/*------------------------------------------------------------------------------------------------------------------------------*/
#define ETH_REG0_BASIC_CONTROL_REG        (0U)
#define ETH_REG1_BASIC_STATUS_REG         (1U)
#define ETH_REG2_PHY_IDENTIFIER1_REG      (2U)
#define ETH_REG3_PHY_IDENTIFIER2_REG      (3U)
#define ETH_REG17_MODE_CONTROL_REG        (17U)
#define ETH_REG27_CONTROL_INDICATION_REG  (27U)
#define ETH_REG30_INTERRUPT_MASK_REG      (30U)
#define ETH_REG31_PHY_SPECIAL_CONTROL_REG (31U)

/* Soft reset request.                                          */
#define ETH_REG0_SW_RESET                (0x8000U)
#define ETH_REG0_NEAR_LOOPBACK_ON        (0x4000U)
#define ETH_REG0_NEAR_LOOPBACK_OFF       (0x0000U)
#define ETH_REG0_SPEED_100MBPS           (0x2000U)
#define ETH_REG0_SPEED_10MBPS            (0x0000U)
#define ETH_REG0_AUTONEG_PROC_ON         (0x1000U)
#define ETH_REG0_AUTONEG_PROC_OFF        (0x0000U)
#define ETH_REG0_POWERDOWN_MODE_ON       (0x0800U)
#define ETH_REG0_POWERDOWN_MODE_OFF      (0x0000U)
#define ETH_REG0_ELEC_ISOLATE_ON         (0x0400U)
#define ETH_REG0_ELEC_ISOLATE_OFF        (0x0000U)
#define ETH_REG0_RESTART_AUTONEG         (0x0200U)
#define ETH_REG0_DUPLEX_FULL             (0x0100U)
#define ETH_REG0_DUPLEX_HALF             (0x0000U)
#define ETH_REG0_COLTEST_ON              (0x0008U)
#define ETH_REG0_COLTEST_OFF             (0x0000U)

#define ETH_REG17_ENE_POWERDOWN_MODE_OFF (0x0000U)
#define ETH_REG17_ENE_POWERDOWN_MODE_ON  (0x2000U)
#define ETH_REG17_LOWSQEN_HIGHER         (0x0000U)
#define ETH_REG17_LOWSQEN_LOWER          (0x0800U)
#define ETH_REG17_SMI_WITH_PREAMBLE      (0x0000U)
#define ETH_REG17_SMI_WITHOUT_PREAMBLE   (0x0400U)
/* Only RMII mode.                                              */
#define ETH_REG17_FAR_LOOPBACK_ON        (0x0200U)
#define ETH_REG17_FAR_LOOPBACK_OFF       (0x0000U)
#define ETH_REG17_ALT_INTERRUPT_ENABLE   (0x0040U)
#define ETH_REG17_ALT_INTERRUPT_DISABLE  (0x0000U)
#define ETH_REG17_IGNORE_PHY_ADDR_OFF    (0x0000U)
#define ETH_REG17_IGNORE_PHY_ADDR_ON     (0x0008U)
#define ETH_REG17_FORCE_100TX_LINK_OFF   (0x0000U)
/* Only in test.                                                */
#define ETH_REG17_FORCE_100TX_LINK_ON    (0x0004U)

#define ETH_REG27_AUTOMDIX_ENABLE        (0x0000U)
#define ETH_REG27_AUTOMDIX_DISABLE       (0x8000U)
#define ETH_REG27_MANCHSEL_MDI           (0x0000U)
#define ETH_REG27_MANCHSEL_MDIX          (0x2000U)
#define ETH_REG27_SQE_TEST_ENABLE        (0x0000U)
#define ETH_REG27_SQE_TEST_DISABLE       (0x0800U)
#define ETH_REG27_10BASET_POL_NORMAL     (0x0000U)
#define ETH_REG27_10BASET_POL_REVERSE    (0x0010U)

#define ETH_REG30_INT1_ENABLE            (0x0002U)
#define ETH_REG30_INT1_DISABLE           (0x0000U)
#define ETH_REG30_INT2_ENABLE            (0x0004U)
#define ETH_REG30_INT2_DISABLE           (0x0000U)
#define ETH_REG30_INT3_ENABLE            (0x0008U)
#define ETH_REG30_INT3_DISABLE           (0x0000U)
#define ETH_REG30_INT4_ENABLE            (0x0010U)
#define ETH_REG30_INT4_DISABLE           (0x0000U)
#define ETH_REG30_INT5_ENABLE            (0x0020U)
#define ETH_REG30_INT5_DISABLE           (0x0000U)
#define ETH_REG30_INT6_ENABLE            (0x0040U)
#define ETH_REG30_INT6_DISABLE           (0x0000U)
#define ETH_REG30_INT7_ENABLE            (0x0080U)
#define ETH_REG30_INT7_DISABLE           (0x0000U)

#define ETH_REG31_4B5B_ENCDEC_ENABLE     (0x0040U)
#define ETH_REG31_4B5B_ENCDEC_DISABLE    (0x0000U)
#define ETH_REG31_DATA_SCRMBL_ENABLE     (0x0000U)
#define ETH_REG31_DATA_SCRMBL_DISABLE    (0x0001U)

#define ETH_REG2_DEF_VALUE               (0x0007U)
#define ETH_REG3_DEF_VALUE               (0xC0C4U)
#define ETH_REG16_DEF_VALUE              (0x0040U)

#define ETH_CHECKPOINT_TOTAL          40U
#define ETH_FAILED                    0
#define ETH_PASSED                    1
#define ETH_NC_TYPE                   0x88F7U /* Precision Time Protocol (PTP) over Ethernet (IEEE 1588)  */
#define PHY_TRCV_CTRL_REG             0U
#define PHY_TRCV_STATUS_REG           1U
#define PHY_TRCV_ID1_REG              2U  /* PHY Identifier 1 (0x0141 is set for 88E1112) */
#define FRAME_LEN                     62U       /* Without header and FCS.    */
#define FRAME_LEN_MTU                 1500U     /* Maximum payload size */
#define APP_ETH_MACADDR_LEN           6U
#define STREAMID_LEN                  8U
#define ETHTYPE_LEN                   2U
#define PHY_LINKUP_BIT                0x002CU

#define RX_QUEUE_0                    0U
#define RX_QUEUE_1                    1U
#define RX_QUEUE_2                    2U
#define RX_QUEUE_3                    3U
/* Time-out */
#define ETH_TIMEOUT                   (uint32)0x200000

#define BUFFER_OVERRUN_ERROR          1U
#define CRC_ERROR                     2U
#define UNDERSIZE_PACKET_ERROR        3U
#define OVERSIZE_PACKET_ERROR         4U
#define ALIGNMENT_ERROR               5U

#define ALL_PACKETS                   3U
#define BROADCAST_PACKETS             4U
#define MULTICAST_PACKETS             5U
#define CRC_ALIGN_ERRORS              6U
#define UNDERSIZE_ERRORS              7U
#define OVERSIZE_ERRORS               8U

/*------------------------------------------------------------------------------------------------------------------------------*/

/*------------------------------------------------------------------------------------------------------------------------------*/
/* User configuration                                                                                                           */
/*------------------------------------------------------------------------------------------------------------------------------*/
#define ETH_PHY_ADDR                     (0x1FU)
#define ETH_REG0_NEAR_LOOPBACK_CFG       ETH_REG0_NEAR_LOOPBACK_OFF           /* Near loopback mode. [ON/OFF]                 */
#define ETH_REG0_SPEED_CFG               ETH_REG0_SPEED_100MBPS               /* Ethernet network speed. [10MBPS/100MBPS]     */
#define ETH_REG0_AUTONEG_PROC_CFG        ETH_REG0_AUTONEG_PROC_ON             /* Auto negotiation. [ON/OFF]                   */
#define ETH_REG0_POWERDOWN_MODE_CFG      ETH_REG0_POWERDOWN_MODE_OFF          /* General Powerdown mode. [ON/OFF]             */
#define ETH_REG0_ELEC_ISOLATE_CFG        ETH_REG0_ELEC_ISOLATE_OFF            /* PHY Electrical Isolcation. [ON/OFF]          */
#define ETH_REG0_DUPLEX_CFG              ETH_REG0_DUPLEX_FULL                 /* Duplex mode. [HALF/FULL]                     */
#define ETH_REG0_COLTEST_CFG             ETH_REG0_COLTEST_OFF                 /* Colision Test. [ON/OFF]                      */

#define ETH_REG17_ENE_POWERDOWN_MODE_CFG ETH_REG17_ENE_POWERDOWN_MODE_OFF     /* Energy Detect Powerdown mode. [ON/OFF]       */
#define ETH_REG17_LOWSQEN_CFG            ETH_REG17_LOWSQEN_LOWER              /* Threshold of power down mode. [LOWER/HIGHER] */
#define ETH_REG17_SMI_PREAMBLE_CFG       ETH_REG17_SMI_WITH_PREAMBLE          /* SMI preamble detection. [WITH/WITHOUT]       */
#define ETH_REG17_FAR_LOOPBACK_CFG       ETH_REG17_FAR_LOOPBACK_OFF           /* Far loopback mode. [ON/OFF] (RMII only)      */
#define ETH_REG17_ALT_INTERRUPT_CFG      ETH_REG17_ALT_INTERRUPT_DISABLE      /* Alternative Interrupt. [ENABLE/DISABLE]      */
#define ETH_REG17_IGNORE_PHY_ADDR_CFG    ETH_REG17_IGNORE_PHY_ADDR_OFF        /* Ignore PHY address in SMI. [ON/OFF]          */
#define ETH_REG17_FORCE_100TX_LINK_CFG   ETH_REG17_FORCE_100TX_LINK_OFF       /* Force 100TX-LINK. [ON/OFF] (test only)       */

#define ETH_REG27_AUTOMDIX_CFG           ETH_REG27_AUTOMDIX_DISABLE           /* Auto-MDIX. [ENABLE/DISABLE]                  */
#define ETH_REG27_MANCHSEL_CFG           ETH_REG27_MANCHSEL_MDI               /* Manual Channel Select. [MDI/MDIX]            */
#define ETH_REG27_SQE_TEST_CFG           ETH_REG27_SQE_TEST_DISABLE           /* SQE Test. [ENABLE/DISABLE]                   */
#define ETH_REG27_10BASET_POL_CFG        ETH_REG27_10BASET_POL_NORMAL         /* Polarity of 10Base-T. [NORMAL/REVERSE]       */

#define ETH_REG30_INT1_CFG               ETH_REG30_INT1_DISABLE   /* Rx Auto Negotiation Page interrupt. [ENABLE/DISABLE]     */
#define ETH_REG30_INT2_CFG               ETH_REG30_INT2_DISABLE   /* Parallel Detection Failure interrupt. [ENABLE/DISABLE]   */
#define ETH_REG30_INT3_CFG               ETH_REG30_INT3_DISABLE   /* Auto Negotiation LP Ack interrupt. [ENABLE/DISABLE]      */
#define ETH_REG30_INT4_CFG               ETH_REG30_INT4_DISABLE   /* Link Down interrupt. [ENABLE/DISABLE]                    */
#define ETH_REG30_INT5_CFG               ETH_REG30_INT5_DISABLE   /* Remote Fault detection interrupt. [ENABLE/DISABLE]       */
#define ETH_REG30_INT6_CFG               ETH_REG30_INT6_DISABLE   /* Auto Negotiation completion interrupt. [ENABLE/DISABLE]  */
#define ETH_REG30_INT7_CFG               ETH_REG30_INT7_DISABLE   /* Energy Detect Powerdown interrupt. [ENABLE/DISABLE]      */

#define ETH_REG31_4B5B_ENCDEC_CFG        ETH_REG31_4B5B_ENCDEC_ENABLE         /* 4B5B Enc/Decoding. [ENABLE/DISABLE]          */
#define ETH_REG31_DATA_SCRMBL_CFG        ETH_REG31_DATA_SCRMBL_ENABLE         /* Data Scrambling. [ENABLE/DISABLE]            */

/* Macro to select PHY interface mode for ETND */
#define ETH_ETND_RMII STD_OFF
/*******************************************************************************
**                         Global Data                                        **
*******************************************************************************/

/*******************************************************************************
**                      Global Symbols                                        **
*******************************************************************************/

/*******************************************************************************
**                        Global variables                                    **
*******************************************************************************/
#define SRC_MACADDR_LEN               6U
#define DST_MACADDR_LEN               6U
/* Board MAC address */
uint8 mac_board_addr[ETH_TOTAL_CTRL_CONFIG][SRC_MACADDR_LEN] =
{
  {0x74U, 0x90U, 0x50U, 0x00U, 0x00U, 0x00U},
#if (ETH_TOTAL_CTRL_CONFIG > 1)
  {0x74U, 0x90U, 0x50U, 0x00U, 0x00U, 0x01U}
#endif
};
/* Target MAC address */
uint8 mac_tgt_addr[ETH_TOTAL_CTRL_CONFIG][DST_MACADDR_LEN] =
{
  {0x74U, 0x90U, 0x50U, 0xFFU, 0xFFU, 0xFFU}
#if (ETH_TOTAL_CTRL_CONFIG > 1)
  ,{0x74U, 0x90U, 0x50U, 0xFFU, 0xFFU, 0xFFU}
#endif
};
boolean GaaControllerTest[ETH_TOTAL_CTRL_CONFIG];

static const uint32 GaaPcrRegAddr[] = {
  /* ETND */
  #if (ETH_MACRO_ETND == STD_ON)
  #if (ETH_ETND_RMII == STD_OFF)
  //MII
  REG_PCR(10, 0),           /* P10_0  (ETH0_MII_TXD3)   */
  REG_PCR(10, 1),           /* P10_1  (ETH0_MII_TXD2)   */
  REG_PCR(10, 2),           /* P10_2  (ETH0_MII_TXEN)   */
  REG_PCR(10, 3),           /* P10_3  (ETH0_MII_TXD1)   */
  REG_PCR(10, 4),           /* P10_4  (ETH0_MII_TXD0)   */
  REG_PCR(10, 5),           /* P10_5  (ETH0_MII_TX_CLK) */
  REG_PCR(10, 6),           /* P10_6  (ETH0_MII_TXER)   */
  REG_PCR(10, 7),           /* P10_7  (ETH0_MDIO)       */
  REG_PCR(10, 8),           /* P10_8  (ETH0_MDC)        */
  REG_PCR(10, 9),           /* P10_9  (ETH0_MII_RXD3)   */
  REG_PCR(10, 10),          /* P10_10 (ETH0_MII_RXD2)   */
  REG_PCR(10, 11),          /* P10_11 (ETH0_MII_RXCLK)  */
  REG_PCR(10, 12),          /* P10_12 (ETH0_PHY_INT)    */
  REG_PCR(10, 13),          /* P10_13 (ETH0_LINKSTA)    */
  REG_PCR(10, 14),          /* P10_14 (ETH_PPS0)        */
  REG_PCR(11, 1),           /* P11_1  (ETH_PPS1)        */
  REG_PCR(11, 2),           /* P11_2  (ETH0_MII_RX_ER)  */
  REG_PCR(11, 3),           /* P11_3  (ETH0_MII_RXD1)   */
  REG_PCR(11, 4),           /* P11_4  (ETH0_MII_RXD0)   */
  REG_PCR(11, 5),           /* P11_5  (ETH0_MII_RX_DV)  */
  REG_PCR(12, 4),           /* P12_4  (ETH0_RESET)      */
  #else
  //RMII
  REG_PCR(10, 3),           /* P10_3  (ETH0_RMII_TXD1)  */
  REG_PCR(10, 4),           /* P10_4  (ETH0_RMII_TXD0)  */
  REG_PCR(10, 5),           /* P10_5  (ETH0_MII_TX_CLK) */
  REG_PCR(10, 7),           /* P10_7  (ETH0_MDIO)       */
  REG_PCR(10, 8),           /* P10_8  (ETH0_MDC)        */
  REG_PCR(11, 2),           /* P11_2  (ETH0_RMII_ER)    */
  REG_PCR(11, 3),           /* P11_3  (ETH0_RMII_RXD1)  */
  REG_PCR(11, 4),           /* P11_4  (ETH0_RMII_RXD0)  */
  REG_PCR(11, 5),           /* P11_5  (ETH0_RMII_RX_DV) */
  REG_PCR(11, 6),           /* P11_6  (ETH0RMIITXEN)    */
  #endif /* #if (ETH_ETND_RMII == STD_OFF) */

  //Common
  REG_PCR(12, 4),           /* P12_4  (ETH0_RESET)      */
  #endif /* #if (ETH_MACRO_ETND == STD_ON) */
  /* ETNF-T1S */
  #if (ETH_MACRO_ETNF == STD_ON)
  REG_PCR(10, 0),           /* P10_0  (ETS0_RX_MDC)     */
  REG_PCR(10, 1),           /* P10_1  (ETS0_ED_MDIO)    */
  REG_PCR(10, 2),           /* P10_2  (ETS0_TX)         */
  REG_PCR(10, 12),          /* P10_12 (ETS0_MDC)        */
  REG_PCR(10, 13),          /* P10_13 (ETS0_MDIO)       */
  REG_PCR(10, 14),          /* P10_14 (ETS0_PPS)        */
  #endif /* #if (ETH_MACRO_ETNF == STD_ON) */
  REG_PCR(2, 0),            /* P2_0 (Control JP29)     */
  REG_PCR(3, 0)             /* Dummy unused */
};

static const uint32 GaaPcrRegValue[] = {
  /* ETND */
  #if (ETH_MACRO_ETND == STD_ON)
  #if (ETH_ETND_RMII == STD_OFF)
  PCR_AF9_OUT_SOFTIOCNT,          /* P10_0  (ETH0_MII_TXD3)   */
  PCR_AF9_OUT_SOFTIOCNT,          /* P10_1  (ETH0_MII_TXD2)   */
  PCR_AF9_OUT_SOFTIOCNT,          /* P10_2  (ETH0_MII_TXEN)   */
  PCR_AF9_OUT_SOFTIOCNT,          /* P10_3  (ETH0_MII_TXD1)   */
  PCR_AF9_OUT_SOFTIOCNT,          /* P10_4  (ETH0_MII_TXD0)   */
  PCR_AF9_IN_TXCLK_SOFTIOCNT,     /* P10_5  (ETH0_MII_TX_CLK) */
  PCR_AF9_OUT_SOFTIOCNT,          /* P10_6  (ETH0_MII_TXER)   */
  PCR_AF9_PIPC_SOFTIOCNT,         /* P10_7  (ETH0_MDIO)       */
  PCR_AF9_OUT_SOFTIOCNT,          /* P10_8  (ETH0_MDC)        */
  PCR_AF9_IN_SOFTIOCNT,           /* P10_9  (ETH0_MII_RXD3)   */
  PCR_AF9_IN_SOFTIOCNT,           /* P10_10 (ETH0_MII_RXD2)   */
  PCR_AF9_IN_SOFTIOCNT,           /* P10_11 (ETH0_MII_RXCLK)  */
  PCR_AF9_IN_SOFTIOCNT,           /* P10_12 (ETH0_PHY_INT)    */
  PCR_AF9_IN_SOFTIOCNT,           /* P10_13 (ETH0_LINKSTA)    */
  PCR_AF9_OUT_SOFTIOCNT,          /* P10_14 (ETH_PPS0)        */
  PCR_AF9_OUT_SOFTIOCNT,          /* P11_1  (ETH_PPS1)        */
  PCR_AF9_IN_SOFTIOCNT,           /* P11_2  (ETH0_MII_RX_ER)  */
  PCR_AF9_IN_SOFTIOCNT,           /* P11_3  (ETH0_MII_RXD1)   */
  PCR_AF9_IN_SOFTIOCNT,           /* P11_4  (ETH0_MII_RXD0)   */
  PCR_AF9_IN_SOFTIOCNT,           /* P11_5  (ETH0_MII_RX_DV)  */
  #else
  //RMII
  PCR_AF10_OUT_SOFTIOCNT,         /* P10_3  (ETH0_RMII_TXD1)  */
  PCR_AF10_OUT_SOFTIOCNT,         /* P10_4  (ETH0_RMII_TXD0)  */
  PCR_AF9_IN_TXCLK_SOFTIOCNT,     /* P10_5  (ETH0_MII_TX_CLK) */
  PCR_AF9_PIPC_SOFTIOCNT,         /* P10_7  (ETH0_MDIO)       */
  PCR_AF9_OUT_SOFTIOCNT,          /* P10_8  (ETH0_MDC)        */
  PCR_AF10_IN_SOFTIOCNT,          /* P11_2  (ETH0_RMII_ER)    */
  PCR_AF10_IN_SOFTIOCNT,          /* P11_3  (ETH0_RMII_RXD1)  */
  PCR_AF10_IN_SOFTIOCNT,          /* P11_4  (ETH0_RMII_RXD0)  */
  PCR_AF10_IN_SOFTIOCNT,          /* P11_5  (ETH0_RMII_RX_DV) */
  PCR_AF10_OUT_SOFTIOCNT,         /* P11_6  (ETH0RMIITXEN)    */
  #endif /* #if (ETH_ETND_RMII == STD_OFF) */

  PCR_NML_OUT_SOFTIOCNT,          /* P12_4  (ETH0_RESET)      */
  #endif /* #if (ETH_MACRO_ETND == STD_ON) */
  /* ETNF-T1S */
  #if (ETH_MACRO_ETNF == STD_ON)
  PCR_AF11_PIPC_SOFTIOCNT,  /* P10_0  (ETS0_RX_MDC)     */
  PCR_AF11_PIPC_SOFTIOCNT,  /* P10_1  (ETS0_ED_MDIO)    */
  PCR_AF11_OUT_SOFTIOCNT,   /* P10_2  (ETS0_TX)         */
  PCR_AF11_OUT_SOFTIOCNT,   /* P10_12 (ETS0_MDC)        */
  PCR_AF11_PIPC_SOFTIOCNT,  /* P10_13 (ETS0_MDIO)       */
  PCR_AF11_OUT_SOFTIOCNT,   /* P10_14 (ETS0_PPS)        */
  #endif /* #if (ETH_MACRO_ETNF == STD_ON) */
  PCR_PM_OUT_P2_0           /* P2_0 (Control JP29)     */
};


/*******************************************************************************
**                      ISR Defines                                           **
*******************************************************************************/

/*******************************************************************************
**                      Function                                              **
*******************************************************************************/
/*******************************************************************************
**                      Busy Waiting                                          **
*******************************************************************************/
void wait_usec(uint32 us)
{
  volatile uint32 loopLimit = (((uint32)ETH_CPUCLK_MHZ * us) + 1U) + 1U;
  while (loopLimit--)
  {
      // Do nothing
  }
}

void wait_msec(uint32 ms)
{
  volatile uint32 loopLimit = (ETH_CPUCLK_MHZ * 1000U * ms) + 1U;
  while (loopLimit--)
  {
      // Do nothing
  }
}

/*******************************************************************************
**                      SampleApp variale initial function                    **
*******************************************************************************/
void EthTest_InitSpecificVar(void)
{
  uint32 LucCtrlIdx;
  for (LucCtrlIdx = 0U; LucCtrlIdx < (uint32)ETH_TOTAL_CTRL_CONFIG; LucCtrlIdx++)
  {
    GaaControllerTest[LucCtrlIdx] = ETH_TRUE;
  }
}

/*******************************************************************************
**     Validate the return value of Eth_GetCounterValues                      **
*******************************************************************************/
/* Validate the return value of Eth_GetCounterValues */
Std_ReturnType EthTest_CheckCounterValues(uint8 CtrlIdx, Eth_CounterType * CounterPtr)
{
  Std_ReturnType return_val = E_NOT_OK;
  if ((0 == CounterPtr->DropPktBufOverrun) &&
      (0 == CounterPtr->DropPktCrc) &&
      (0 == CounterPtr->UndersizePkt) &&
      (0 == CounterPtr->OversizePkt) &&
      (0 == CounterPtr->AlgnmtErr))
  {
    return_val = E_OK;
  }
  return return_val;
}

/*******************************************************************************
**     Validate the return value of Eth_GetTxErrorCounterValues               **
*******************************************************************************/
/* Validate the return value of Eth_GetTxErrorCounterValues */
Std_ReturnType EthTest_CheckTxErrorCounterValues(uint8 CtrlIdx, Eth_TxErrorCounterValuesType * TxErrorCounterValues)
{
  /* This feature is not supported */
  return E_OK;
}

/*******************************************************************************
**     Validate the return value of Eth_GetRxStats                            **
*******************************************************************************/
/* Validate the return value of Eth_GetRxStats */
Std_ReturnType EthTest_CheckRxStats(uint8 CtrlIdx, Eth_RxStatsType * RxStats)
{
  Std_ReturnType return_val = E_NOT_OK;
  if ((ETH_TX_SAMPLE_TOTAL == RxStats->RxStatsPkts) &&
      (0 == RxStats->RxStatsBroadcastPkts) &&
      (RX_MULTICAST_FRAME_TOTAL == RxStats->RxStatsMulticastPkts) &&
      (0 == RxStats->RxStatsCrcAlignErrors) &&
      (0 == RxStats->RxStatsUndersizePkts) &&
      (0 == RxStats->RxStatsOversizePkts))
  {
    return_val = E_OK;
  }
  return return_val;
}

/*******************************************************************************
**     Validate the return value of Eth_GetTxStats                            **
*******************************************************************************/
/* Validate the return value of Eth_GetTxStats */
Std_ReturnType EthTest_CheckTxStats(uint8 CtrlIdx, Eth_TxStatsType * TxStats)
{
  Std_ReturnType return_val = E_NOT_OK;
  if ((OCTET_TOTAL == TxStats->TxNumberOfOctets) &&
      (TX_MULTICAST_FRAME_TOTAL == TxStats->TxNUcastPkts) &&
      (RX_UNICAST_FRAME_TOTAL == TxStats->TxUniCastPkts))
  {
    return_val = E_OK;
  }
  return return_val;
}

/*******************************************************************************
**                      Mcu Initialization                                    **
*******************************************************************************/
void Mcu_Init(void)
{
  /**********************************************************/
  /* Standby Controller                                      */

  /* Release the write protection of Standby controller register.*/
  MSRKCPROT = ENABLE_WRITE_KEY_CODE;
  /* Enable ETND0 and ETNF0 */
  MSR_ETND = 0x0;
  MSR_ETNF = 0x0;

  /*Set the write protection of Standby controller registers.*/
  MSRKCPROT = DISABLE_WRITE_KEY_CODE;

  /* Enable interrupts */
  ENABLE_INTERRUPT();
}

void Clock_Init(void)
{
  /* Setting CLock for U5L ETND0 as CLK_P100 100MHz and ETNF0 as CLK_BUS2 120MHz. */

  /**********************/
  /* HSIntOSC(200[MHz]) */
  /**********************/
  /* (After Power On Reset or System Reset1 release the HSIntOSC starts operation.) */

  /* Wait to HSIntOSC clock is stable(HSOSCS.HSOSCSTAB = 1). */
  while ((HSOSCS & 0x00000002ul) != 0x00000002ul);

  /* HSIntOSC stops operation in stand-by mode(HSOSCSTPM.MOSCSTPMSK = 0). */
  CLKKCPROT1  = ENABLE_WRITE_KEY_CODE;
  HSOSCSTPM   = 0x00000000UL;
  CLKKCPROT1  = DISABLE_WRITE_KEY_CODE;
  
  /* for SGMII 20Mhz*/
  /* Sequence of Figure 13.9 */

  /* Release the write protection of Clock controller register */
  CLKKCPROT1 = ENABLE_WRITE_KEY_CODE;

  /* Figure 13.9 Note 1 */
  /* Follow the procedure given below for starting the PLL by using PLLENTRG (Table 13.11 Note 2) */
  /* 1. Confirm that the Main OSC is stable */
  /*    Follow the procedure given below for starting the Main OSC by using MOSCENTRG (Table 13.14 Note 2) */
  /* 1.1. Confirm that the Main OSC is stopped (MOSCS.MOSCEN = 0 & MOSCS.MOSCSTAB = 0) */
  if((MOSCS & 0x3) == (uint32)0x0U)
  {
    /* 1.2. Start the Main OSC (MOSCE.MOSCENTRG = 1) */
    MOSCE = (uint32)0x1U;
    /* 1.3. Confirm that the Main OSC has been stable (MOSCS.MOSCEN = 1 & MOSCS.MOSCSTAB = 1) */
    while( (MOSCS & 0x3) != (uint32)0x3U );
    /* 1.4. Read the MOSCS.MOSCSTAB = 1 four times */
    (void)MOSCS;  /* 1st read */
    (void)MOSCS;  /* 2nd read */
    (void)MOSCS;  /* 3rd read */
    (void)MOSCS;  /* 4th read */
  }

  /* 2. Confirm that the PLL is stopped (PLLS.PLLCLKEN = 0 & PLLS.PLLCLKSTAB = 0) */
  if((PLLS & 0x3) == (uint32)0x0)
  {
    /* 3. Start the PLL (PLLE.PLLENTRG = 1) */
    PLLE = 0x1U;

    /* 4. Confirm that the PLL has been stable (PLLS.PLLCLKEN = 1 & PLLS.PLLCLKSTAB = 1) */
    while ( PLLS != (uint32)0x3U );

    /* 5. Read the PLLS.PLLCLKSTAB = 1 four times */
    (void)PLLS;   /* 1st read */
    (void)PLLS;   /* 2nd read */
    (void)PLLS;   /* 3rd read */
    (void)PLLS;   /* 4th read */
  }

  /* Selected Clock source ID=0:CLK_PLL1O */
  CKS_SYS1C = 0x00000000UL;
  CKS_SYS0C = 0x00000000UL;

  /* Confirm completion of selection (CKSSYS1S.SYSCLKSACT = 0) */
  while ((CKS_SYS1S & 0x00000001UL) != 0x00000000UL);
  /* Confirm completion of selection (CKSSYS0S.SYSCLKSACT = 0) */
  while ((CKS_SYS0S & 0x00000001UL) != 0x00000000UL);

  /* Set PLL input clock SYS0_CLOCK as CLK_MOSC. */
  CKS_PLLINC = 0x00000000UL;

  /* Confirm completion of selection (CKSPLLINS.PLLINSACT = 0) */
  while ((CKS_PLLINS & 0x00000001UL) != 0x00000000UL);

  /* Setting the default value for bit CKDPLL1C.PLLCLKDCSID = 0000 */
  CKD_PLL1C = 0x00000000UL;
  /* Setting the default value for bit CKDPLL0C.PLLCLKDCSID = 0000 */
  CKD_PLL0C = 0x00000000UL;

  /* Verify Clock output corresponds to the actual divisor setting in bit CKDPLL1C.PLLCLKDCSID */
  while ((CKD_PLL1S & (uint32)0x2) != (uint32)0x2U);

  /* Verify Clock output corresponds to the actual divisor setting in bit CKDPLL0C.PLLCLKDCSID */
  while ((CKD_PLL0S & (uint32)0x2) != (uint32)0x2U);

  /* Set the write protection of Clock controller */
  CLKKCPROT1 = DISABLE_WRITE_KEY_CODE;
}

/*******************************************************************************
**                      Wdg Initialization                                    **
*******************************************************************************/
void Wdg_Init(void)
{
  /* Do nothing */
}

/*******************************************************************************
**                      Port mode settting                                    **
*******************************************************************************/
void Set_Portpin_to_High(uint8 port_Id,uint8 Pin_Id)
{ 
  *((volatile uint16 *)REG_P(port_Id)) |=(1<<Pin_Id);
}

void Set_Portpin_to_Low(uint8 port_Id,uint8 Pin_Id)
{
  *((volatile uint16 *)REG_P(port_Id)) &= (~(1<<Pin_Id));
}

/*******************************************************************************
**                      Port Initialization                                   **
*******************************************************************************/
void Port_Init(void)
{
  volatile uint32 LulCount;
  volatile uint32 *LpPcrReg;
  volatile uint16 *addr = 0;
  volatile uint16 val  = 0;
  uint32 LultempRegval = 0;

  LulCount = 0UL;

  /* Register Protection Disable */
  REG_PKCPROT = KCPROT_SET;

  /* Set Port Write Enable Register(IP0, AP2, AP0, P27, P21, P20, P19, P18, P13, P12, P11, P10, P09, P08, P03, P02,
   P01, P00) */
  REG_PWE = 0x04513FFFUL;

  do
  {
    LpPcrReg = (volatile uint32*)(GaaPcrRegAddr[LulCount]);

    /* Read */
    LultempRegval = *LpPcrReg;

    /* Modify */
    LultempRegval = (LultempRegval & (~PCR_MASK)) | GaaPcrRegValue[LulCount];

    /* Write */
    *LpPcrReg = LultempRegval;

    LulCount++;
  } while (GaaPcrRegAddr[LulCount] != (uint32)REG_PCR(3, 0));

  #if ((ETH_MACRO_ETND == STD_ON) && (ETH_MACRO_ETNF == STD_ON))
  Set_Portpin_to_Low(2,0);
  #elif (ETH_MACRO_ETNF == STD_ON)
  Set_Portpin_to_Low(2,0);
  #else
  Set_Portpin_to_High(2,0);
  #endif

  /*======================================================*/
  /* RESET of Ether PHY asserted and de-asserted to reset */
  /*======================================================*/
  /* RESET de-asserted (Normal mode) via ETH0RESET(P12_4=LO) */
  /* ETH0RESET(P12_4=0) */
  addr = (volatile uint16 *)REG_P(12);
  val  = *addr;
  val &= ~0x0010U;
  *addr = val;

  ETH_WAIT_NS(100 * 1000); /* 100us */

  /* ETH0RESET(P12_4=1) */
  addr = (volatile uint16 *)REG_P(12);
  val  = *addr;
  val |= 0x0010U;
  *addr = val;

  ETH_WAIT_NS( 16 * 1000); /* 16us */

  /* Wait for TRESET(Minimum reset pulse width during normal operation: 10ms) */
  ETH_WAIT_NS(10 * 1000 * 1000);

  /* Register Protection Enable */
  REG_PKCPROT = KCPROT_CLR;
  REG_PWE = 0x00000000UL;
}

/*******************************************************************************
**                      PHY Initialization                                    **
*******************************************************************************/
void Eth_InitMii(uint8 LucCtrlIdx);

Std_ReturnType Phy_Init(P2CONST(Eth_ConfigType, AUTOMATIC, ETH_APPL_CONST) CfgPtr, uint8 ctrlIdx)
{
  Std_ReturnType LucResult = E_NOT_OK;
  uint16 LusRegValue;
  uint32 LulDelayCounter = 0;
  switch (CfgPtr->pCtrlConfig->pEthConfig[ctrlIdx].enEthPHYInterface)
  {
  case ETH_MII:

    Eth_InitMii(ctrlIdx);
    do
    {
      /* Read the state register of the PHY(8700). */
      Eth_ReadMii(ctrlIdx, PHY_TRCV_IDX, PHY_TRCV_STATUS_REG, &LusRegValue);

      LulDelayCounter++;
    } while ((LusRegValue & PHY_LINKUP_BIT) != PHY_LINKUP_BIT && LulDelayCounter < ETH_TIMEOUT);

    if (LulDelayCounter < ETH_TIMEOUT)
    {
      LucResult = E_OK;
    }
    break;

  case ETH_RMII:
    Eth_InitMii(ctrlIdx);
    do
    {
      /* Read the state register of the PHY(8720). */
      Eth_ReadMii(ctrlIdx, PHY_TRCV_IDX, PHY_TRCV_STATUS_REG, &LusRegValue);

      LulDelayCounter++;
    } while ((LusRegValue & PHY_LINKUP_BIT) != PHY_LINKUP_BIT && LulDelayCounter < ETH_TIMEOUT);

    if (LulDelayCounter < ETH_TIMEOUT)
    {
      LucResult = E_OK;
    }
    break;

  #if (ETH_MACRO_ETNB == STD_ON || ETH_MACRO_ETND == STD_ON || ETH_MACRO_ETNE == STD_ON)
  case ETH_SGMII:

    Eth_InitSgmii(ctrlIdx);
    LucResult = E_OK;

    break;
  #endif
  
  #if (ETH_MACRO_ETNF == STD_ON || ETH_MACRO_ETNE == STD_ON)
  case ETH_T1S:

    Eth_InitT1s(ctrlIdx);
    do
    {
      /* Read the state register of the PHY(CT25205). */
      Eth_ReadMii(ctrlIdx, PHY_TRCV_IDX, PHY_TRCV_STATUS_REG, &LusRegValue);

      LulDelayCounter++;
    } while ((LusRegValue & PHY_LINKUP_BIT) != PHY_LINKUP_BIT && LulDelayCounter < ETH_TIMEOUT);

    if (LulDelayCounter < ETH_TIMEOUT)
    {
      LucResult = E_OK;
    }
    break;
  #endif

  default:;
  }
  return LucResult;
}

void R_ETNF_ConfigPLCA (uint8 LucCtrlIdx)
{
  uint16 vs;

    /* Software reset. */
  Eth_WriteMii(LucCtrlIdx, ETH_PHY_ADDR, ETH_REG0_BASIC_CONTROL_REG, ETH_REG0_SW_RESET);

  // - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
  // Check content of some T1S-PHY register                   (content)
  // - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
  Eth_ReadMii (LucCtrlIdx, ETH_PHY_ADDR, 0, &vs); // CONTROL     -> 0x0000
  Eth_ReadMii (LucCtrlIdx, ETH_PHY_ADDR, 1, &vs); // STATUS      -> 0x0809
  Eth_ReadMii (LucCtrlIdx, ETH_PHY_ADDR, 2, &vs); // PHYID0      -> 0xB824
  Eth_ReadMii (LucCtrlIdx, ETH_PHY_ADDR, 3, &vs); // PHYID1      -> 0x2B01
  vs = regRead (LucCtrlIdx, 0x3F8000); // CTIPVER     -> 0x20C2

  // - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
  // Setup T1S-PHY
  // - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
  regWrite (LucCtrlIdx, 0x3F8001, 0x0003);      // T1STWEAKS, set PKTLOOP, Set 0x8003 for PHY LOOPBACK on
  vs = regRead  (LucCtrlIdx, 0x3F8001);         // T1STWEAKS, -> 0x8003/0x0003
  
  Eth_WriteMii (LucCtrlIdx, ETH_PHY_ADDR, 0 , 0x1000);     // CONTROL  , set LCTL
  Eth_ReadMii  (LucCtrlIdx, ETH_PHY_ADDR, 0 , &vs);        // CONTROL  , -> 0x1000
 
  regWrite (LucCtrlIdx, 0x3FCA02, 0x0800);      // PLCACTRL1, set NCNT=8, ID=0
  vs = regRead  (LucCtrlIdx, 0x3FCA02);         // PLCACTRL1, -> 0x0800

  vs = regRead (LucCtrlIdx, 0x3FCA03);          // PLCAST, check PST -> 0x0000
  
}

void Eth_InitT1s(uint8 LucCtrlIdx)
{
  /* Configure PLCA */
  R_ETNF_ConfigPLCA(LucCtrlIdx);
  uint16 vs;
  do
  {
    /* Checking status of the attached transceiver */ 
    vs = regRead(LucCtrlIdx, 0x3F8006); // T1STXCST, check TXCST status NORMAL
    
  } while( ( vs & 0x07 ) != 0x00 );
  
  regWrite(LucCtrlIdx, 0x3F8005, 0x0002 ); // T1STXCCTL: PHY CONFIG Request

  Eth_ReadMii (LucCtrlIdx, 1, 2 , &vs); // PHYID0
  Eth_ReadMii (LucCtrlIdx, 1, 3 , &vs); // PHYID1
 
  Eth_ReadMii (LucCtrlIdx, 1, 0x18, &vs); // XCVR_ANALOG_SET_2
  vs |= 0x6000;                           // Set 14:13 -> 11B
  Eth_WriteMii(LucCtrlIdx, 1, 0x18, vs );
 
  Eth_ReadMii (LucCtrlIdx, 1, 0x1F, &vs); // XCVR_ANALOG_SET_9
  vs |= 0x0018;                          // Set 4:3 -> 11B
  Eth_WriteMii(LucCtrlIdx, 1, 0x1F, vs );
 
  Eth_ReadMii (LucCtrlIdx, 1, 0x18, &vs); // XCVR_ANALOG_SET_2
  Eth_ReadMii (LucCtrlIdx, 1, 0x1F, &vs); // XCVR_ANALOG_SET_9

  /* Set Normal Mode */

  regWrite(LucCtrlIdx, 0x3F8005, 0x0000); // T1STXCCTL: PHY RESET/NORMAL Request

  do
  {
   vs = regRead(LucCtrlIdx, 0x3F8006); // T1STXCST, check TXCST status NORMAL
    
  } while( ( vs & 0x07 ) != 0x00 );

  regWrite (LucCtrlIdx, 0x3FCA01, 0x8000 ); // PLCACTRL0, set PLCA EN
  do
  {
   vs = regRead (LucCtrlIdx, 0x3FCA01); // PLCACTRL0, -> 0x8000
  } while( ( vs & 0x8000 ) != 0x8000 );
}

/******************************************************************************/
/* Write PHY's register follow clause 45.                                     */
/******************************************************************************/
void regWrite(uint8 LucCtrlIdx, uint32 regAddr45, uint16 reg_val)
{
  uint16 mmd      = ((uint16)(regAddr45 >> 16) & 0x001F);
  uint16 reg_addr = ((uint16)(regAddr45 >>  0) & 0xFFFF);
  
  Eth_WriteMii (LucCtrlIdx, ETH_PHY_ADDR, 13, 0x0000 | mmd); // MMD
  Eth_WriteMii (LucCtrlIdx, ETH_PHY_ADDR, 14, reg_addr    );
  Eth_WriteMii (LucCtrlIdx, ETH_PHY_ADDR, 13, 0x4000 | mmd); // MMD + SEL_DATA
  Eth_WriteMii (LucCtrlIdx, ETH_PHY_ADDR, 14, reg_val     );
}

/******************************************************************************/
/* Read PHY's register follow clause 45.                                      */
/******************************************************************************/
uint16 regRead(uint8 LucCtrlIdx, uint32 regAddr45)
{
  uint16 mmd      = ((uint16)(regAddr45 >> 16) & 0x001F);
  uint16 reg_addr = ((uint16)(regAddr45 >>  0) & 0xFFFF);
  uint16 reg_val;

  Eth_WriteMii (LucCtrlIdx, ETH_PHY_ADDR, 13, 0x0000 | mmd); // MMD
  Eth_WriteMii (LucCtrlIdx, ETH_PHY_ADDR, 14, reg_addr);
  Eth_WriteMii (LucCtrlIdx, ETH_PHY_ADDR, 13, 0x4000 | mmd); // MMD + SEL_DATA
  Eth_ReadMii  (LucCtrlIdx, ETH_PHY_ADDR, 14, &reg_val);
  return reg_val;
}

/******************************************************************************/
/* Initialize the PHY(8700)                                                   */
/******************************************************************************/
void Eth_InitMii(uint8 LucCtrlIdx)
{
  /* Initialize PHY(8700) for Ethernet */
  #if (ETH_CTRL_ENABLE_MII == STD_ON)
  /* Software reset. */
  Eth_WriteMii(LucCtrlIdx, ETH_PHY_ADDR, ETH_REG0_BASIC_CONTROL_REG, ETH_REG0_SW_RESET);

  ETH_WAIT_NS(256 * 1000); /* 256us */

  /* Setting PHY to auto-negotiate 100Mbps*/
  Eth_WriteMii(LucCtrlIdx, ETH_PHY_ADDR, ETH_REG0_BASIC_CONTROL_REG,
    ETH_REG0_NEAR_LOOPBACK_CFG         |
    ETH_REG0_SPEED_CFG                 |
    ETH_REG0_AUTONEG_PROC_CFG          |
    ETH_REG0_POWERDOWN_MODE_CFG        |
    ETH_REG0_ELEC_ISOLATE_CFG          |
    ETH_REG0_DUPLEX_CFG                |
    ETH_REG0_COLTEST_CFG);
  #endif
}

/******************************************************************************/
/* Initialize SGMII registers for ETNB1                                       */
/******************************************************************************/
void Eth_InitSgmii(uint8 LucCtrlIdx)
{
#if (ETH_CTRL_ENABLE_MII == STD_ON)
  uint16 LusPhySts;

  /* Release power down mode of PHY */
  Eth_WriteMii(LucCtrlIdx, 1, 22, 0);
  Eth_WriteMii(LucCtrlIdx, 1,  0, 0x1140);

  /* Activate Enhanced SGMII (flow control) with default 100 Mbit/s speed in PHY, enable SGMII CLK */
  Eth_WriteMii(LucCtrlIdx, 1, 22, 2);
  Eth_WriteMii(LucCtrlIdx, 1, 16, 0x090c);
  Eth_WriteMii(LucCtrlIdx, 1, 26, 0x2014);
  Eth_WriteMii(LucCtrlIdx, 1,  0, 0x9040);

  /* No Loopback, Soft Reset PHY to start, so that also auto negotiation starts */
  Eth_WriteMii(LucCtrlIdx, 1, 22, 0);
  Eth_WriteMii(LucCtrlIdx, 1,  0, 0x9340);

  /* Wait until link is up */
  do{
    Eth_ReadMii(LucCtrlIdx, 1, 1, &LusPhySts);
  }while((LusPhySts & 0x0004) != 0x0004); /* Link is up */
#endif
}

void Eth_EnableIsr(void)
{
  DISABLE_INTERRUPT();
  /* ETND0 ISR */
  NVIC_EnableIRQ((IRQn_Type)Interrupt184_IRQn);
  NVIC_EnableIRQ((IRQn_Type)Interrupt185_IRQn);
  NVIC_EnableIRQ((IRQn_Type)Interrupt186_IRQn);
  NVIC_EnableIRQ((IRQn_Type)Interrupt187_IRQn);
  NVIC_EnableIRQ((IRQn_Type)Interrupt190_IRQn);

  /* ETNF0 ISR */
  NVIC_EnableIRQ((IRQn_Type)Interrupt166_IRQn);
  NVIC_EnableIRQ((IRQn_Type)Interrupt167_IRQn);
  NVIC_EnableIRQ((IRQn_Type)Interrupt168_IRQn);

  ENABLE_INTERRUPT();
}
/******************************************************************************
**                          End of File                                      **
*******************************************************************************/
