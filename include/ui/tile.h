#pragma once

#include <Arduino.h>
#include <stdint.h>

#include "lvgl.h"
#include "persist/settings.h"
#include "signals/signal_table.h"
#include "state/vehicle_state.h"

lv_obj_t* tile_create(lv_obj_t* parent, SignalId id,
                      const SignalDef& def, RenderMode mode);

void tile_update(lv_obj_t* tile, const SignalDef& def,
                 const SignalValue& val, bool stale);

SignalId tile_signal_id(const lv_obj_t* tile);
