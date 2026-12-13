//
// What a PC program has switched on over the serial port.
//
// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Ronny Hansen
// RetroCore Labs - TDV2USB, Tandberg TDV 2200 S keyboard to USB adapter
//

#include "tdv_control.h"

#include <stddef.h>

void tdv_control_reset(TdvControl *control)
{
    if (control == NULL)
    {
        return;
    }
    control->special_keys = false;
    control->raw_codes = false;
}

TdvAction tdv_control_take(TdvControl *control, uint8_t byte)
{
    if (control == NULL)
    {
        return TDV_ACTION_NONE;
    }
    if (byte < TDV_CONTROL_FIRST)
    {
        return TDV_ACTION_TO_KEYBOARD;
    }
    switch (byte)
    {
    case TDV_CONTROL_IDENTIFY:
        return TDV_ACTION_IDENTIFY;
    case TDV_CONTROL_SPECIAL_ON:
        control->special_keys = true;
        break;
    case TDV_CONTROL_SPECIAL_OFF:
        control->special_keys = false;
        break;
    case TDV_CONTROL_RAW_ON:
        control->raw_codes = true;
        break;
    case TDV_CONTROL_RAW_OFF:
        control->raw_codes = false;
        break;
    default:
        break;
    }
    return TDV_ACTION_NONE;
}

bool tdv_control_may_type(const TdvControl *control, const TdvStroke *stroke)
{
    if ((control == NULL) || (stroke == NULL) || control->raw_codes)
    {
        return false;
    }
    return control->special_keys || !stroke->special;
}
