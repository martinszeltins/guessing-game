/* word-repository.h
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

G_BEGIN_DECLS

#define WORD_TYPE_REPOSITORY (word_repository_get_type())
G_DECLARE_INTERFACE (WordRepository, word_repository, WORD, REPOSITORY, GObject)

/**
 * WordRepositoryInterface:
 * @get_random_word: Get a random word from the repository
 * @get_word_count: Get the total number of words available
 *
 * Interface for word repository implementations.
 * This follows the Dependency Inversion Principle - high-level modules
 * depend on abstractions, not concretions.
 */
struct _WordRepositoryInterface
{
    GTypeInterface parent_iface;
    
    /* Virtual methods */
    const char* (*get_random_word) (WordRepository *self);
    guint       (*get_word_count)  (WordRepository *self);
};

/* Interface methods */
const char* word_repository_get_random_word (WordRepository *self);
guint       word_repository_get_word_count  (WordRepository *self);

G_END_DECLS
