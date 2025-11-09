/* word-repository.c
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

#include "word-repository.h"

G_DEFINE_INTERFACE (WordRepository, word_repository, G_TYPE_OBJECT)

static void
word_repository_default_init (WordRepositoryInterface *iface)
{
    /* Set default implementations to NULL - concrete classes must implement */
    iface->get_random_word = NULL;
    iface->get_word_count = NULL;
}

/**
 * word_repository_get_random_word:
 * @self: a #WordRepository
 *
 * Gets a random word from the repository.
 *
 * Returns: (transfer none): a random word string, or NULL on error
 */
const char*
word_repository_get_random_word (WordRepository *self)
{
    WordRepositoryInterface *iface;
    
    g_return_val_if_fail (WORD_IS_REPOSITORY (self), NULL);
    
    iface = WORD_REPOSITORY_GET_IFACE (self);
    g_return_val_if_fail (iface->get_random_word != NULL, NULL);
    
    return iface->get_random_word (self);
}

/**
 * word_repository_get_word_count:
 * @self: a #WordRepository
 *
 * Gets the total number of words in the repository.
 *
 * Returns: the number of available words
 */
guint
word_repository_get_word_count (WordRepository *self)
{
    WordRepositoryInterface *iface;
    
    g_return_val_if_fail (WORD_IS_REPOSITORY (self), 0);
    
    iface = WORD_REPOSITORY_GET_IFACE (self);
    g_return_val_if_fail (iface->get_word_count != NULL, 0);
    
    return iface->get_word_count (self);
}
