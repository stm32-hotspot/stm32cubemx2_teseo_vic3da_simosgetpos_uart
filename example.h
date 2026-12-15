/**
  ******************************************************************************
  * file           : example.h
  * brief          : Header for example.c.
  *                  This file contains example-specific declarations to interface with main().
  ******************************************************************************
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef EXAMPLE_H
#define EXAMPLE_H

/* Includes ------------------------------------------------------------------*/
#include <inttypes.h> /* PRIx8 macros family */
#include <stdio.h>
#include <string.h> /* strlen */

#include "mx_hal_def.h"       /* aliases to the target-specific generated code */
#include "mx_teseo_vic3da.h"
#include "mx_basic_stdio_app.h"
#include "teseo_vic3da_conf.h"

/* Adapt the configured GNSS driver to the application-level interface. */
typedef teseo_vic3da_object_t app_gnss_object_t;
typedef teseo_vic3da_msg_t app_gnss_message_t;

#define APP_GNSS_GET_OBJECT()                 TESEO_GNSS_GETOBJECT()
#define APP_GNSS_INSTANCE_ID                  TESEO_GNSS_INSTANCE_ID
#define APP_GNSS_INIT(object, instance_id)    teseo_vic3da_drv_init((object), (instance_id))
#define APP_GNSS_REGISTER_CALLBACKS(object)   teseo_drv_register_callbacks(object)
#define APP_GNSS_I2C_BACKGROUND_PROCESS()     teseo_vic3da_drv_i2c_background_process()
#define APP_GNSS_GET_MESSAGE(object)          teseo_vic3da_drv_get_message(object)
#define APP_GNSS_RELEASE_MESSAGE(object, msg) teseo_vic3da_drv_release_message((object), (msg))
#define APP_GNSS_RESET(object)                teseo_drv_reset_module(object)
#define APP_GNSS_DEINIT(object)               teseo_vic3da_drv_deinit(object)
#define APP_GNSS_I2C_BUS                      TESEO_GNSS_I2C_BUS

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/* Exported types ------------------------------------------------------------*/
/* The volatile qualifier ensures the content of variables of this type is always visible in the debugger. */
typedef volatile enum
{
  EXEC_STATUS_ERROR   = -1, /* problem encountered         */
  EXEC_STATUS_UNKNOWN = 0,  /* default value               */
  EXEC_STATUS_INIT_OK = 1,  /* app_init ran as expected    */
  EXEC_STATUS_OK      = 2   /* application ran as expected */
} app_status_t;

/* Exported constants --------------------------------------------------------*/
/* Exported macros -----------------------------------------------------------*/
/* Exported functions ------------------------------------------------------- */

/** brief:  User application initialization.
  * retval: example status (see app_status_t)
  */
app_status_t app_init(void);

/** brief:  User application processing.
  * retval: example status (see app_status_t)
  */
app_status_t app_process(void);
void GNSSResetModule(void);
uint8_t GNSS_PRINT(char *p_buffer);
uint8_t GNSS_PUTC(char p_char);
/** brief:  User application de-init.
  * retval: example status (see app_status_t)
  */
app_status_t app_deinit(void);

#if (CONFIG_USE_FEATURE == 1)
static void app_cfg_msg_list(uint32_t low_mask, uint32_t high_mask);
static void app_en_feature(char *command);
static void app_geofence_cfg(char *command);
#endif /* CONFIG_USE_FEATURE */

/** logging macro - just redirects to printf()
  * libc's stdout is redirected to UART thanks to the Basic stdio utility.
  *
  * @user You can enable logs by defining USE_TRACE=1 in the build options.
  */
#if defined(USE_TRACE) && USE_TRACE != 0
#define PRINTF(...)    printf(__VA_ARGS__)
#else
#define PRINTF(...)
#endif /* defined(USE_TRACE) && USE_TRACE != 0 */

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* EXAMPLE_H */
