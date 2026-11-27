#include <xmc_common.h>
#include <xmc_gpio.h>
#include <stdint.h>
#include <string.h>

/* =========================================================
 * Morse timing (ITU standard)
 * ========================================================= */

#define DOT_MS              100U
#define DASH_MS            (3U * DOT_MS)

#define SYMBOL_GAP_MS       DOT_MS
#define LETTER_GAP_MS      (3U * DOT_MS)
#define WORD_GAP_MS        (7U * DOT_MS)

#define MESSAGE_PAUSE_MS    5000U

/* =========================================================
 * Hardware configuration
 * ========================================================= */

#define LED1_PIN           P1_1

/* =========================================================
 * System tick
 * ========================================================= */

volatile uint32_t ms_ticks = 0;

/*
 * SysTick interrupt occurs every 1 ms.
 */
void SysTick_Handler(void)
{
    ms_ticks++;
}

/*
 * Blocking delay based on the 1 ms SysTick counter.
 */
void delay_ms(uint32_t milliseconds)
{
    uint32_t start = ms_ticks;

    while ((uint32_t)(ms_ticks - start) < milliseconds)
    {
        /* Wait for SysTick */
    }
}

/* =========================================================
 * LED initialization
 * ========================================================= */

void init_led(void)
{
    XMC_GPIO_CONFIG_t led_config =
    {
        .mode = XMC_GPIO_MODE_OUTPUT_PUSH_PULL,
        .output_level = XMC_GPIO_OUTPUT_LEVEL_LOW,
        .output_strength = XMC_GPIO_OUTPUT_STRENGTH_MEDIUM
    };

    XMC_GPIO_Init(LED1_PIN, &led_config);
}

/* =========================================================
 * Morse code lookup table
 *
 * Based on the letters and figures in the assignment's
 * provided Morse code reference.
 * ========================================================= */

typedef struct
{
    char character;
    const char *code;
} MorseEntry;

static const MorseEntry morse_table[] =
{
    /* Letters */
    {'A', ".-"    },
    {'B', "-..."  },
    {'C', "-.-."  },
    {'D', "-.."   },
    {'E', "."     },
    {'F', "..-."  },
    {'G', "--."   },
    {'H', "...." },
    {'I', ".."   },
    {'J', ".---" },
    {'K', "-.-"  },
    {'L', ".-.."  },
    {'M', "--"   },
    {'N', "-."   },
    {'O', "---"  },
    {'P', ".--."  },
    {'Q', "--.-"  },
    {'R', ".-."   },
    {'S', "..."  },
    {'T', "-"    },
    {'U', "..-"  },
    {'V', "...-" },
    {'W', ".--"  },
    {'X', "-..-" },
    {'Y', "-.--" },
    {'Z', "--.." },

    /* Figures */
    {'0', "-----"},
    {'1', ".----"},
    {'2', "..---"},
    {'3', "...--"},
    {'4', "....-"},
    {'5', "....."},
    {'6', "-...."},
    {'7', "--..."},
    {'8', "---.."},
    {'9', "----."}
};

/* =========================================================
 * Return Morse code for a character
 * ========================================================= */

const char *get_morse_code(char character)
{
    /* Convert lowercase to uppercase */
    if (character >= 'a' && character <= 'z')
    {
        character = character - 'a' + 'A';
    }

    for (uint32_t i = 0;
         i < (sizeof(morse_table) / sizeof(morse_table[0]));
         i++)
    {
        if (morse_table[i].character == character)
        {
            return morse_table[i].code;
        }
    }

    /* Character not supported */
    return NULL;
}

/* =========================================================
 * Send one Morse character using LED1
 * ========================================================= */

void send_character(char character)
{
    const char *code = get_morse_code(character);

    if (code == NULL)
    {
        return;
    }

    uint32_t length = strlen(code);

    for (uint32_t i = 0; i < length; i++)
    {
        /* Turn LED ON */
        XMC_GPIO_ToggleOutput(LED1_PIN);

        if (code[i] == '.')
        {
            delay_ms(DOT_MS);
        }
        else if (code[i] == '-')
        {
            delay_ms(DASH_MS);
        }

        /* Turn LED OFF */
        XMC_GPIO_ToggleOutput(LED1_PIN);

        /* Gap between symbols within the same character */
        if (i < (length - 1U))
        {
            delay_ms(SYMBOL_GAP_MS);
        }
    }
}

/* =========================================================
 * Send a complete Morse message
 *
 * Timing:
 *  - Between symbols of one character: 1 unit
 *  - Between letters:                3 units
 *  - Between words:                 7 units
 * ========================================================= */

void send_morse_message(const char *message)
{
    uint32_t i = 0;

    while (message[i] != '\0')
    {
        /* Skip spaces */
        if (message[i] == ' ')
        {
            i++;
            continue;
        }

        /* Send current character */
        send_character(message[i]);

        /* Check what follows the current character */
        if (message[i + 1U] == ' ')
        {
            /* Word gap */
            delay_ms(WORD_GAP_MS);

            /* Skip spaces */
            while (message[i + 1U] == ' ')
            {
                i++;
            }
        }
        else if (message[i + 1U] != '\0')
        {
            /* Letter gap */
            delay_ms(LETTER_GAP_MS);
        }

        i++;
    }
}

/* =========================================================
 * Main
 * ========================================================= */

int main(void)
{
    /* Initialize LED1 */
    init_led();

    /* Initialize SysTick for 1 ms interrupts */
    SysTick_Config(SystemCoreClock / 1000U);

    /* Message to transmit */
    const char message[] = "I CAN MORSE";

    while (1)
    {
        /* Transmit message */
        send_morse_message(message);

        /* Pause for 5 seconds after transmission */
        delay_ms(MESSAGE_PAUSE_MS);
    }
}
