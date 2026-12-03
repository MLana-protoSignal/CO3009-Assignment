#include <stdio.h>
#include <string.h>
#include "display.h"
#include "lcd_i2c.h"
#include "fsm_traffic.h"
#include "fsm_ui.h"

#define LCD_COLS 16            /* the UI uses 2 rows x 16 columns */
#define LCD_ROWS 2
#define LINE_LEN (LCD_COLS + 1)

/* Full redraw period: display_task runs every 20 ms -> 50 calls = 1 s */
#define REFRESH_CALLS 50

/* defined in lcd_i2c.c: result of the last HAL_I2C_Master_Transmit */
extern volatile HAL_StatusTypeDef lcd_i2c_status;

static char shown[LCD_ROWS][LCD_COLS];     /* what has been sent to the LCD queue */
static char target[LCD_ROWS][LCD_COLS];
static uint8_t refresh_cnt = 0;

/* Force the next display_task() to resend every cell.
 * 0xFF never appears in target[], so every cell counts as "changed". */
void display_invalidate(void){
    memset(shown, 0xFF, sizeof(shown));
}

void display_init(void){
    display_invalidate();               /* do not assume the LCD is blank */
    refresh_cnt = 0;
}

/* copy a line into target[], padded with spaces */
static void set_line(uint8_t row, const char *text){
    uint8_t i = 0;
    while (i < LCD_COLS && text[i] != '\0'){ target[row][i] = text[i]; i++; }
    while (i < LCD_COLS) target[row][i++] = ' ';
}

/* Send only what changed: for each row, one SetCursor + the characters between
 * the first and the last changed cell. At most 2 x (1 + 16) queue entries, so the
 * 128-entry queue of the LCD driver can never overflow (it is only fed when idle). */
static void send_changes(void){
    uint8_t r, c;
    for (r = 0; r < LCD_ROWS; r++){
        int8_t first = -1, last = -1;
        for (c = 0; c < LCD_COLS; c++){
            if (target[r][c] != shown[r][c]){
                if (first < 0) first = (int8_t)c;
                last = (int8_t)c;
            }
        }
        if (first < 0) continue;

        char buf[LCD_COLS + 1];
        uint8_t n = (uint8_t)(last - first + 1);
        memcpy(buf, &target[r][first], n);
        buf[n] = '\0';
        LCD_SetCursor(r, (uint8_t)first);
        LCD_SendString(buf);
        memcpy(&shown[r][first], &target[r][first], n);
    }
}

static const char *const color_txt[] = { "DO  ", "XANH", "VANG", "TAT " };

static const char *mode_txt(void){
    return traffic_is_manual() ? " MAN" : "AUTO";
}

/* "  25s" style countdown, 4 chars ("--" when unknown) */
static void fmt_count(char *out, int16_t s){
    if (s < 0) strcpy(out, " --s");
    else {
        if (s > 999) s = 999;
        snprintf(out, 8, "%3us", (unsigned)s);
    }
}

/* LIGHT screen
 *   1:XANH  25s AUTO      road 1 colour + countdown, mode
 *   2:DO    28s *MOI      road 2 colour + countdown, HOLD (MAN) / *MOI (new times pending) */
static void render_light(char *l0, char *l1){
    char c1[8], c2[8];
    const char *tag = "    ";

    fmt_count(c1, traffic_remaining(ROAD_1));
    fmt_count(c2, traffic_remaining(ROAD_2));

    if (traffic_is_manual() &&
        traffic_color(ROAD_1) != LIGHT_AMBER && traffic_color(ROAD_2) != LIGHT_AMBER)
        tag = "HOLD";
    else if (memcmp(&cfg_pending, &cfg_active, sizeof(time_cfg_t)) != 0)
        tag = "*MOI";

    snprintf(l0, LINE_LEN, "1:%s %s %s", color_txt[traffic_color(ROAD_1)], c1, mode_txt());
    snprintf(l1, LINE_LEN, "2:%s %s %s", color_txt[traffic_color(ROAD_2)], c2, tag);
}

/* TEMP / HUMI screens
 *   NHIET DO    AUTO
 *   T = 26.5 C                                                   */
static void render_env(char *l0, char *l1, uint8_t is_temp){
    snprintf(l0, LINE_LEN, "%-12s%s", is_temp ? "NHIET DO" : "DO AM", mode_txt());

    if (!sensor_valid){
        snprintf(l1, LINE_LEN, "%s",
                 (sensor_err_consec >= SENSOR_FAIL_MAX) ? "Loi cam bien DHT" : "Dang doc DHT20");
    } else if (is_temp){
        int16_t t = sensor_temp_x10;
        const char *sign = "";
        if (t < 0){ sign = "-"; t = (int16_t)-t; }
        snprintf(l1, LINE_LEN, "T = %s%d.%d%cC", sign, t / 10, t % 10, (char)0xDF);  /* 0xDF = degree */
    } else {
        snprintf(l1, LINE_LEN, "H = %u.%u %%", (unsigned)(sensor_humi_x10 / 10),
                 (unsigned)(sensor_humi_x10 % 10));
    }
}

/* SET screens
 *   SET XANH L1  1/4      item name, road, step
 *   <30s> DO L2: 33s      value being set + the red time it produces on the other road */
static void render_set(char *l0, char *l1){
    uint8_t item  = (uint8_t)(setmodes - 1);
    uint8_t road  = item >> 1;
    uint8_t amber = item & 1;
    unsigned v    = amber ? cfg_edit.amber[road] : cfg_edit.green[road];
    uint8_t other = road ^ 1;

    snprintf(l0, LINE_LEN, "SET %s L%u  %u/4", amber ? "VANG" : "XANH",
             (unsigned)((road & 1) + 1), (unsigned)((item & 3) + 1));
    snprintf(l1, LINE_LEN, "<%2us> DO L%u:%3us", v % 100, (unsigned)((other & 1) + 1),
             (unsigned)(cfg_red_time(&cfg_edit, other) % 1000));
}

void display_task(void){
    char l0[LINE_LEN], l1[LINE_LEN];
    ui_notice_t n;

    if (!LCD_IsIdle()) return;          /* LCD not initialised yet, or previous update still being sent */

    /* Self-healing: resend everything once per second, and right away
     * if the last I2C write failed (the driver does not report errors). */
    if (lcd_i2c_status != HAL_OK || ++refresh_cnt >= REFRESH_CALLS){
        refresh_cnt = 0;
        display_invalidate();
    }

    n = ui_notice();

    if (setmodes == 0 && n == NOTICE_SAVED){
        snprintf(l0, LINE_LEN, "DA LUU CAI DAT");
        snprintf(l1, LINE_LEN, "Ap dung o ky sau");
    } else if (setmodes == 0 && n == NOTICE_CANCELED){
        snprintf(l0, LINE_LEN, "HUY CAI DAT");
        snprintf(l1, LINE_LEN, "Giu nguyen TG");
    } else if (setmodes != 0){
        render_set(l0, l1);
    } else switch (fsm_ui_state()){
        case UI_VIEW_TEMP: render_env(l0, l1, 1); break;
        case UI_VIEW_HUMI: render_env(l0, l1, 0); break;
        default:           render_light(l0, l1);  break;
    }

    set_line(0, l0);
    set_line(1, l1);
    send_changes();
}
