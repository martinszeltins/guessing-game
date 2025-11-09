/* static-word-repository.c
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

#include "static-word-repository.h"
#include <stdlib.h>
#include <time.h>

/**
 * StaticWordRepository:
 *
 * Contains a predefined set of words for the guessing game.
 * Implements the WordRepository interface.
 */
struct _StaticWordRepository
{
    GObject parent_instance;
    
    /* Private members */
    char **words;
    guint word_count;
    gboolean random_initialized;
};

/* Static word list - these are our 10 predefined words */
static const char *DEFAULT_WORDS[] = {
    "apple",
    "banana",
    "orange",
    "grape",
    "mango",
    "cherry",
    "strawberry",
    "blueberry",
    "watermelon",
    "pineapple"
};

static void static_word_repository_word_repository_iface_init (WordRepositoryInterface *iface);

G_DEFINE_FINAL_TYPE_WITH_CODE (StaticWordRepository, static_word_repository, G_TYPE_OBJECT,
                              G_IMPLEMENT_INTERFACE (WORD_TYPE_REPOSITORY,
                                                    static_word_repository_word_repository_iface_init))

/* WordRepository interface implementation */
static const char*
static_word_repository_get_random_word (WordRepository *repository)
{
    StaticWordRepository *self = STATIC_WORD_REPOSITORY (repository);
    guint index;
    
    g_return_val_if_fail (self->words != NULL, NULL);
    g_return_val_if_fail (self->word_count > 0, NULL);
    
    /* Initialize random seed if not done yet */
    if (!self->random_initialized) {
        srand ((unsigned int)time (NULL));
        self->random_initialized = TRUE;
    }
    
    /* Get random index */
    index = rand () % self->word_count;
    
    return self->words[index];
}

static guint
static_word_repository_get_word_count (WordRepository *repository)
{
    StaticWordRepository *self = STATIC_WORD_REPOSITORY (repository);
    
    return self->word_count;
}

static void
static_word_repository_word_repository_iface_init (WordRepositoryInterface *iface)
{
    iface->get_random_word = static_word_repository_get_random_word;
    iface->get_word_count = static_word_repository_get_word_count;
}

/* GObject implementation */
static void
static_word_repository_finalize (GObject *object)
{
    StaticWordRepository *self = STATIC_WORD_REPOSITORY (object);
    
    if (self->words) {
        for (guint i = 0; i < self->word_count; i++) {
            g_free (self->words[i]);
        }
        g_free (self->words);
    }
    
    G_OBJECT_CLASS (static_word_repository_parent_class)->finalize (object);
}

static void
static_word_repository_class_init (StaticWordRepositoryClass *klass)
{
    GObjectClass *object_class = G_OBJECT_CLASS (klass);
    
    object_class->finalize = static_word_repository_finalize;
}

static void
static_word_repository_init (StaticWordRepository *self)
{
    /* Initialize with default words */
    self->word_count = G_N_ELEMENTS (DEFAULT_WORDS);
    self->words = g_new (char*, self->word_count);
    self->random_initialized = FALSE;
    
    /* Copy words to our own memory */
    for (guint i = 0; i < self->word_count; i++) {
        self->words[i] = g_strdup (DEFAULT_WORDS[i]);
    }
}

/**
 * static_word_repository_new:
 *
 * Creates a new StaticWordRepository instance.
 *
 * Returns: (transfer full): a new #StaticWordRepository
 */
StaticWordRepository*
static_word_repository_new (void)
{
    return g_object_new (STATIC_TYPE_WORD_REPOSITORY, NULL);
}
