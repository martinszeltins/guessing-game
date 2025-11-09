/* game-engine.c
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

#include "game-engine.h"
#include <string.h>

/**
 * GameEngine:
 * @word_repository: The word repository for getting target words
 * @state: Current game state
 * @target_word: The word the user needs to guess
 * @current_guess: The user's current input
 * @result_message: Message to display to user
 *
 * Core game engine that manages all game logic and state.
 * This follows the Single Responsibility Principle.
 */
struct _GameEngine
{
    GObject parent_instance;
    
    /* Dependencies (injected) */
    WordRepository *word_repository;
    
    /* Game state */
    GameState state;
    char *target_word;
    char *current_guess;
    char *result_message;
};

enum {
    PROP_0,
    PROP_WORD_REPOSITORY,
    N_PROPS
};

enum {
    SIGNAL_STATE_CHANGED,
    SIGNAL_CURRENT_GUESS_CHANGED,
    N_SIGNALS
};

static GParamSpec *properties[N_PROPS];
static guint signals[N_SIGNALS];

G_DEFINE_FINAL_TYPE (GameEngine, game_engine, G_TYPE_OBJECT)

/* Private methods */
static void game_engine_set_state (GameEngine *self, GameState new_state);
static void game_engine_set_current_guess (GameEngine *self, const char *guess);
static void game_engine_set_result_message (GameEngine *self, const char *message);
static gboolean game_engine_is_guess_correct (GameEngine *self, const char *guess);

/* GObject implementation */
static void
game_engine_get_property (GObject    *object,
                         guint       prop_id,
                         GValue     *value,
                         GParamSpec *pspec)
{
    GameEngine *self = GAME_ENGINE (object);
    
    switch (prop_id) {
        case PROP_WORD_REPOSITORY:
            g_value_set_object (value, self->word_repository);
            break;
        default:
            G_OBJECT_WARN_INVALID_PROPERTY_ID (object, prop_id, pspec);
            break;
    }
}

static void
game_engine_set_property (GObject      *object,
                         guint         prop_id,
                         const GValue *value,
                         GParamSpec   *pspec)
{
    GameEngine *self = GAME_ENGINE (object);
    
    switch (prop_id) {
        case PROP_WORD_REPOSITORY:
            g_clear_object (&self->word_repository);
            self->word_repository = g_value_dup_object (value);
            break;
        default:
            G_OBJECT_WARN_INVALID_PROPERTY_ID (object, prop_id, pspec);
            break;
    }
}

static void
game_engine_finalize (GObject *object)
{
    GameEngine *self = GAME_ENGINE (object);
    
    g_clear_object (&self->word_repository);
    g_clear_pointer (&self->target_word, g_free);
    g_clear_pointer (&self->current_guess, g_free);
    g_clear_pointer (&self->result_message, g_free);
    
    G_OBJECT_CLASS (game_engine_parent_class)->finalize (object);
}

static void
game_engine_class_init (GameEngineClass *klass)
{
    GObjectClass *object_class = G_OBJECT_CLASS (klass);
    
    object_class->get_property = game_engine_get_property;
    object_class->set_property = game_engine_set_property;
    object_class->finalize = game_engine_finalize;
    
    /* Properties */
    properties[PROP_WORD_REPOSITORY] = 
        g_param_spec_object ("word-repository",
                           "Word Repository",
                           "The repository to get words from",
                           WORD_TYPE_REPOSITORY,
                           G_PARAM_READWRITE | 
                           G_PARAM_CONSTRUCT_ONLY |
                           G_PARAM_STATIC_STRINGS);
    
    g_object_class_install_properties (object_class, N_PROPS, properties);
    
    /* Signals */
    signals[SIGNAL_STATE_CHANGED] = 
        g_signal_new ("state-changed",
                     G_TYPE_FROM_CLASS (klass),
                     G_SIGNAL_RUN_LAST,
                     0, NULL, NULL, NULL,
                     G_TYPE_NONE, 1,
                     G_TYPE_UINT);
                     
    signals[SIGNAL_CURRENT_GUESS_CHANGED] = 
        g_signal_new ("current-guess-changed",
                     G_TYPE_FROM_CLASS (klass),
                     G_SIGNAL_RUN_LAST,
                     0, NULL, NULL, NULL,
                     G_TYPE_NONE, 1,
                     G_TYPE_STRING);
}

static void
game_engine_init (GameEngine *self)
{
    /* Initialize with default values */
    self->state = GAME_STATE_READY;
    self->target_word = NULL;
    self->current_guess = g_strdup ("");
    self->result_message = g_strdup ("Ready to start!");
}

/* Public API */

/**
 * game_engine_new:
 * @word_repository: (transfer none): The word repository to use
 *
 * Creates a new game engine with the specified word repository.
 * This follows Dependency Injection pattern.
 *
 * Returns: (transfer full): a new #GameEngine
 */
GameEngine*
game_engine_new (WordRepository *word_repository)
{
    g_return_val_if_fail (WORD_IS_REPOSITORY (word_repository), NULL);
    
    return g_object_new (GAME_TYPE_ENGINE,
                        "word-repository", word_repository,
                        NULL);
}

/**
 * game_engine_start_new_game:
 * @self: a #GameEngine
 *
 * Starts a new game by selecting a random word and setting state to PLAYING.
 */
void
game_engine_start_new_game (GameEngine *self)
{
    const char *new_word;
    
    g_return_if_fail (GAME_IS_ENGINE (self));
    g_return_if_fail (self->word_repository != NULL);
    
    /* Get a random word from repository */
    new_word = word_repository_get_random_word (self->word_repository);
    
    if (new_word == NULL) {
        g_warning ("Failed to get random word from repository");
        return;
    }
    
    /* Set new target word */
    g_clear_pointer (&self->target_word, g_free);
    self->target_word = g_strdup (new_word);
    
    /* Reset current guess */
    game_engine_set_current_guess (self, "");
    
    /* Update state and message */
    game_engine_set_result_message (self, "Enter your guess...");
    game_engine_set_state (self, GAME_STATE_PLAYING);
}

/**
 * game_engine_update_guess:
 * @self: a #GameEngine
 * @current_guess: the user's current guess
 *
 * Updates the current guess display in real-time as user types.
 */
void
game_engine_update_guess (GameEngine *self, const char *current_guess)
{
    g_return_if_fail (GAME_IS_ENGINE (self));
    g_return_if_fail (current_guess != NULL);
    
    /* Only update if game is in progress */
    if (self->state != GAME_STATE_PLAYING) {
        return;
    }
    
    game_engine_set_current_guess (self, current_guess);
}

/**
 * game_engine_submit_guess:
 * @self: a #GameEngine
 *
 * Submits the current guess and evaluates whether it's correct.
 */
void
game_engine_submit_guess (GameEngine *self)
{
    g_return_if_fail (GAME_IS_ENGINE (self));
    
    /* Only process submission if game is in progress */
    if (self->state != GAME_STATE_PLAYING) {
        return;
    }
    
    /* Check if guess is correct */
    if (game_engine_is_guess_correct (self, self->current_guess)) {
        game_engine_set_result_message (self, "You Win! 🎉");
        game_engine_set_state (self, GAME_STATE_WON);
    } else {
        game_engine_set_result_message (self, "Try Again! 🤔");
        game_engine_set_state (self, GAME_STATE_LOST);
    }
}

/**
 * game_engine_reset:
 * @self: a #GameEngine
 *
 * Resets the game to the ready state.
 */
void
game_engine_reset (GameEngine *self)
{
    g_return_if_fail (GAME_IS_ENGINE (self));
    
    g_clear_pointer (&self->target_word, g_free);
    game_engine_set_current_guess (self, "");
    game_engine_set_result_message (self, "Ready to start!");
    game_engine_set_state (self, GAME_STATE_READY);
}

/* Getters */

/**
 * game_engine_get_state:
 * @self: a #GameEngine
 *
 * Gets the current game state.
 *
 * Returns: the current #GameState
 */
GameState
game_engine_get_state (GameEngine *self)
{
    g_return_val_if_fail (GAME_IS_ENGINE (self), GAME_STATE_READY);
    
    return self->state;
}

/**
 * game_engine_get_target_word:
 * @self: a #GameEngine
 *
 * Gets the current target word (for debugging/testing purposes).
 *
 * Returns: (transfer none): the target word, or NULL if no game in progress
 */
const char*
game_engine_get_target_word (GameEngine *self)
{
    g_return_val_if_fail (GAME_IS_ENGINE (self), NULL);
    
    return self->target_word;
}

/**
 * game_engine_get_current_guess:
 * @self: a #GameEngine
 *
 * Gets the user's current guess.
 *
 * Returns: (transfer none): the current guess string
 */
const char*
game_engine_get_current_guess (GameEngine *self)
{
    g_return_val_if_fail (GAME_IS_ENGINE (self), NULL);
    
    return self->current_guess;
}

/**
 * game_engine_get_result_message:
 * @self: a #GameEngine
 *
 * Gets the current result/status message.
 *
 * Returns: (transfer none): the result message
 */
const char*
game_engine_get_result_message (GameEngine *self)
{
    g_return_val_if_fail (GAME_IS_ENGINE (self), NULL);
    
    return self->result_message;
}

/* Private helper methods */

static void
game_engine_set_state (GameEngine *self, GameState new_state)
{
    if (self->state != new_state) {
        self->state = new_state;
        g_signal_emit (self, signals[SIGNAL_STATE_CHANGED], 0, new_state);
    }
}

static void
game_engine_set_current_guess (GameEngine *self, const char *guess)
{
    if (g_strcmp0 (self->current_guess, guess) != 0) {
        g_free (self->current_guess);
        self->current_guess = g_strdup (guess);
        g_signal_emit (self, signals[SIGNAL_CURRENT_GUESS_CHANGED], 0, self->current_guess);
    }
}

static void
game_engine_set_result_message (GameEngine *self, const char *message)
{
    g_free (self->result_message);
    self->result_message = g_strdup (message);
}

static gboolean
game_engine_is_guess_correct (GameEngine *self, const char *guess)
{
    if (self->target_word == NULL || guess == NULL) {
        return FALSE;
    }
    
    /* Case-insensitive comparison */
    return g_ascii_strcasecmp (self->target_word, guess) == 0;
}
