/* static-word-repository.h
 *
 * Copyright 2025 martins
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

#include <glib-object.h>
#include "word-repository.h"

G_BEGIN_DECLS

#define STATIC_TYPE_WORD_REPOSITORY (static_word_repository_get_type())
G_DECLARE_FINAL_TYPE (StaticWordRepository, static_word_repository, STATIC, WORD_REPOSITORY, GObject)

/**
 * StaticWordRepository:
 *
 * A concrete implementation of WordRepository that contains
 * a fixed set of predefined words. This follows the Open/Closed
 * Principle - we can extend behavior via new implementations
 * without modifying existing code.
 */

StaticWordRepository* static_word_repository_new (void);

G_END_DECLS
