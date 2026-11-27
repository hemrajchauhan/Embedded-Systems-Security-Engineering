#include <stdint.h>
#include <stdbool.h>
#include "xmc_gpio.h"

/* =========================================================
 * Hardware mapping: XMC4500 Relax Lite Kit
 * ========================================================= */

#define LED1_PORT       XMC_GPIO_PORT1
#define LED1_PIN       1U

#define BUTTON1_PORT    XMC_GPIO_PORT1
#define BUTTON1_PIN   14U

#define BUTTON2_PORT    XMC_GPIO_PORT1
#define BUTTON2_PIN   15U

/* =========================================================
 * Morse timing
 * ========================================================= */

#define DOT_MS             100U
#define DASH_MS            (3U * DOT_MS)

#define ELEMENT_GAP_MS     DOT_MS
#define LETTER_GAP_MS     (3U * DOT_MS)
#define WORD_GAP_MS      (7U * DOT_MS)

#define DEBOUNCE_MS        20U
#define LOOP_DELAY_MS       1U

/* =========================================================
 * Millisecond time base
 * ========================================================= */

static volatile uint32_t system_ms = 0U;

void SysTick_Handler(void)
{
    system_ms++;
}

static uint32_t millis(void)
{
    return system_ms;
}

static void delay_ms(uint32_t duration)
{
    uint32_t start = millis();

    while ((uint32_t)(millis() - start) < duration)
    {
        /* Wait for SysTick */
    }
}

/* =========================================================
 * GPIO initialization
 * ========================================================= */

static void initialize_gpio(void)
{
    XMC_GPIO_CONFIG_t led_config = {
        .mode = XMC_GPIO_MODE_OUTPUT_PUSH_PULL,
        .output_level = XMC_GPIO_OUTPUT_LEVEL_LOW,
        .output_strength = XMC_GPIO_OUTPUT_STRENGTH_MEDIUM
    };

    XMC_GPIO_CONFIG_t button_config = {
        .mode = XMC_GPIO_MODE_INPUT_TRISTATE
    };

    /* LED1: P1.1 */
    XMC_GPIO_Init(P1_1, &led_config);

    /* Button1: P1.14 */
    XMC_GPIO_Init(P1_14, &button_config);

    /* Button2: P1.15 */
    XMC_GPIO_Init(P1_15, &button_config);
}

/* =========================================================
 * Morse lookup table
 *
 * Index 0-25  : A-Z
 * Index 26-35 : 0-9
 * ========================================================= */

static const char *morse_table[] = {
    /* Letters */
    ".-",       /* A */
    "-...",     /* B */
    "-.-.",     /* C */
    "-..",      /* D */
    ".",        /* E */
    "..-.",     /* F */
    "--.",      /* G */
    "....",     /* H */
    "..",       /* I */
    ".---",     /* J */
    "-.-",      /* K */
    ".-..",     /* L */
    "--",       /* M */
    "-.",       /* N */
    "---",      /* O */
    ".--.",     /* P */
    "--.-",     /* Q */
    ".-.",      /* R */
    "...",      /* S */
    "-",        /* T */
    "..-",      /* U */
    "...-",     /* V */
    ".--",      /* W */
    "-..-",     /* X */
    "-.--",     /* Y */
    "--..",     /* Z */

    /* Digits */
    "-----",    /* 0 */
    ".----",    /* 1 */
    "..---",    /* 2 */
    "...--",    /* 3 */
    "....-",    /* 4 */
    ".....",    /* 5 */
    "-....",    /* 6 */
    "--...",    /* 7 */
    "---..",    /* 8 */
    "----."    /* 9 */
};

/* =========================================================
 * LED control
 * ========================================================= */

static void led_on(void)
{
    XMC_GPIO_SetOutputHigh(LED1_PORT, LED1_PIN);
}

static void led_off(void)
{
    XMC_GPIO_SetOutputLow(LED1_PORT, LED1_PIN);
}

/* =========================================================
 * Morse transmission
 * ========================================================= */

static void send_symbol(char symbol)
{
    if (symbol == '.')
    {
        led_on();
        delay_ms(DOT_MS);
    }
    else if (symbol == '-')
    {
        led_on();
        delay_ms(DASH_MS);
    }

    led_off();
}

static void send_character(const char *code)
{
    while (*code != '\0')
    {
        send_symbol(*code);

        code++;

        /* 1-unit gap between elements of the same character */
        if (*code != '\0')
        {
            delay_ms(ELEMENT_GAP_MS);
        }
    }
}

static int character_to_index(char character)
{
    if (character >= 'A' && character <= 'Z')
    {
        return character - 'A';
    }

    if (character >= '0' && character <= '9')
    {
        return 26 + (character - '0');
    }

    return -1;
}

static void send_morse_message(const char *message)
{
    while (*message != '\0')
    {
        if (*message == ' ')
        {
            /* Word gaps are handled after the previous character */
            message++;
        }
        else
        {
            int index = character_to_index(*message);

            if (index >= 0)
            {
                send_character(morse_table[index]);
            }

            message++;

            if (*message == ' ')
            {
                /* Skip consecutive spaces */
                while (*message == ' ')
                {
                    message++;
                }

                /* 7-unit word gap */
                delay_ms(WORD_GAP_MS);
            }
            else if (*message != '\0')
            {
                /* 3-unit letter gap */
                delay_ms(LETTER_GAP_MS);
            }
        }
    }

    led_off();
}

/* =========================================================
 * Button handling and debounce
 *
 * Active LOW:
 * true  = released
 * false = pressed
 * ========================================================= */

typedef struct
{
    bool stable_state;
    bool previous_sample;

    uint32_t candidate_since_ms;
    uint32_t event_time_ms;

    bool pressed_event;
    bool released_event;
} Button_t;

static Button_t button1;
static Button_t button2;

static bool read_button1(void)
{
    return (XMC_GPIO_GetInput(BUTTON1_PORT, BUTTON1_PIN) != 0U);
}

static bool read_button2(void)
{
    return (XMC_GPIO_GetInput(BUTTON2_PORT, BUTTON2_PIN) != 0U);
}

static void initialize_button(Button_t *button, bool initial_state)
{
    button->stable_state = initial_state;
    button->previous_sample = initial_state;

    button->candidate_since_ms = millis();
    button->event_time_ms = millis();

    button->pressed_event = false;
    button->released_event = false;
}

static void update_button(Button_t *button, bool sample)
{
    uint32_t now = millis();

    button->pressed_event = false;
    button->released_event = false;

    /* Detect raw input change */
    if (sample != button->previous_sample)
    {
        button->previous_sample = sample;
        button->candidate_since_ms = now;
    }

    /* Accept state after it has been stable for debounce period */
    if ((uint32_t)(now - button->candidate_since_ms) >= DEBOUNCE_MS)
    {
        if (button->stable_state != button->previous_sample)
        {
            button->stable_state = button->previous_sample;

            /* Timestamp of the initial sampled transition */
            button->event_time_ms = button->candidate_since_ms;

            if (button->stable_state == false)
            {
                button->pressed_event = true;
            }
            else
            {
                button->released_event = true;
            }
        }
    }
}

/*
 * Synchronize buttons after blocking transmission.
 * Events occurring during transmission are ignored.
 */

static void synchronize_buttons(void)
{
    bool state1 = read_button1();
    bool state2 = read_button2();

    initialize_button(&button1, state1);
    initialize_button(&button2, state2);
}

/* =========================================================
 * Button1 time measurement
 * ========================================================= */

static uint32_t button1_press_count = 0U;

static uint32_t first_button1_time = 0U;
static uint32_t previous_button1_time = 0U;
static uint32_t last_button1_interval = 0U;

static void register_button1_press(uint32_t press_time)
{
    if (button1_press_count == 0U)
    {
        /* Time from boot to first press */
        first_button1_time = press_time;
    }
    else
    {
        /* Interval from previous press */
        last_button1_interval = press_time - previous_button1_time;
    }

    previous_button1_time = press_time;
    button1_press_count++;
}

/* =========================================================
 * Integer to decimal string
 *
 * No leading zeros.
 * No sprintf().
 * ========================================================= */

static void uint32_to_string(uint32_t value, char *buffer)
{
    char temp[10];
    uint32_t digits = 0U;
    uint32_t i;

    if (value == 0U)
    {
        buffer[0] = '0';
        buffer[1] = '\0';
        return;
    }

    while (value > 0U)
    {
        temp[digits++] = (char)('0' + (value % 10U));
        value /= 10U;
    }

    for (i = 0U; i < digits; i++)
    {
        buffer[i] = temp[digits - 1U - i];
    }

    buffer[digits] = '\0';
}

/* =========================================================
 * Button2 measurement transmission
 * ========================================================= */

static void send_measurement(void)
{
    uint32_t value;
    char number[11];

    if (button1_press_count == 0U)
    {
        value = 0U;
    }
    else if (button1_press_count == 1U)
    {
        value = first_button1_time;
    }
    else
    {
        value = last_button1_interval;
    }

    uint32_to_string(value, number);

    send_morse_message(number);
}

/* =========================================================
 * Button lock
 * ========================================================= */

typedef enum
{
    LOCK_NONE,
    LOCK_BUTTON1,
    LOCK_BUTTON2
} ButtonLock_t;

static ButtonLock_t button_lock = LOCK_NONE;

/* =========================================================
 * Main
 * ========================================================= */

int main(void)
{
    initialize_gpio();

    /* SysTick interrupt every 1 ms */
    SysTick_Config(SystemCoreClock / 1000U);

    /* Initialize buttons from actual input states */
    initialize_button(&button1, read_button1());
    initialize_button(&button2, read_button2());

    button_lock = LOCK_NONE;

    while (1)
    {
        bool sample1 = read_button1();
        bool sample2 = read_button2();

        update_button(&button1, sample1);
        update_button(&button2, sample2);

        /* =================================================
         * No button currently owns the lock
         * ================================================= */

        if (button_lock == LOCK_NONE)
        {
            bool button1_wins = false;
            bool button2_wins = false;

            if (button1.pressed_event && button2.pressed_event)
            {
                /*
                 * Both events occurred during this polling cycle.
                 * Select the event with the earlier timestamp.
                 * If timestamps match, Button1 wins.
                 */
                if ((int32_t)(button1.event_time_ms -
                           button2.event_time_ms) <= 0)
                {
                    button1_wins = true;
                }
                else
                {
                    button2_wins = true;
                }
            }
            else if (button1.pressed_event)
            {
                button1_wins = true;
            }
            else if (button2.pressed_event)
            {
                button2_wins = true;
            }

            /* Button1 wins */
            if (button1_wins)
            {
                button_lock = LOCK_BUTTON1;

                /* Capture press time before transmission */
                register_button1_press(button1.event_time_ms);

                send_morse_message("I CAN MORSE");

                /* Ignore button events during transmission */
                synchronize_buttons();

                /* Unlock if Button1 is already released */
                if (button1.stable_state == true)
                {
                    button_lock = LOCK_NONE;
                }
            }

            /* Button2 wins */
            else if (button2_wins)
            {
                button_lock = LOCK_BUTTON2;

                send_measurement();

                /* Ignore button events during transmission */
                synchronize_buttons();

                /* Unlock if Button2 is already released */
                if (button2.stable_state == true)
                {
                    button_lock = LOCK_NONE;
                }
            }
        }

        /* =================================================
         * Button1 owns the lock
         * ================================================= */

        else if (button_lock == LOCK_BUTTON1)
        {
            /* Button2 is ignored until Button1 is released */
            if (button1.released_event)
            {
                button_lock = LOCK_NONE;
            }
        }

        /* =================================================
         * Button2 owns the lock
         * ================================================= */

        else if (button_lock == LOCK_BUTTON2)
        {
            /* Button1 is ignored until Button2 is released */
            if (button2.released_event)
            {
                button_lock = LOCK_NONE;
            }
        }

        delay_ms(LOOP_DELAY_MS);
    }
}
