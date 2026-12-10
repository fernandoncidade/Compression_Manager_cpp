// SPDX-License-Identifier: AGPL-3.0-only
#include "ginter_02_update_compression_menus.hpp"
#include "source/InterfaceCore/intercore_01_InterfaceGrafica.hpp"

void update_compression_menus(InterfaceGrafica* self) {
    if (self) {
        self->select_compression_method();
    }
}
