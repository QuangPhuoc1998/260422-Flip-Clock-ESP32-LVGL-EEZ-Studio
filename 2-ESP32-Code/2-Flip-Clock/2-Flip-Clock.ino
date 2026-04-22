#define LV_CONF_INCLUDE_SIMPLE
#include "lv_conf.h"
#include <lvgl.h>
#include <PINS_JC4827W543.h>
#include "TAMC_GT911.h" 
#include "esp_psram.h"

// Other libraries
#include <WiFi.h>
#include <time.h>

#define WIFI_SSID "Mochibaby"
#define WIFI_PASS "Mochi@123"

#define NTP_SERVER "pool.ntp.org"
#define GMT_OFFSET_SEC (7 * 3600) // GMT+7 timezone
#define DAYLIGHT_OFFSET_SEC 0

#define ENC_CLK 5
#define ENC_DT  14
#define ENC_SW  9

// ZZE Studio generated code
#include "ui.h"
#include "screens.h"
#include "images.h"
#include "fonts.h"
#include "actions.h"
#include "vars.h"
#include "styles.h"

// Touch Controller
#define TOUCH_SDA 8
#define TOUCH_SCL 4
#define TOUCH_INT 3
#define TOUCH_RST 38
#define TOUCH_WIDTH 480
#define TOUCH_HEIGHT 272
TAMC_GT911 touchController = TAMC_GT911(TOUCH_SDA, TOUCH_SCL, TOUCH_INT, TOUCH_RST, TOUCH_WIDTH, TOUCH_HEIGHT);

// Display global variables
uint32_t screenWidth;
uint32_t screenHeight;
uint32_t bufSize;
lv_display_t *disp;
lv_color_t *disp_draw_buf;

// LVGL calls this function to print log information
void my_print(lv_log_level_t level, const char *buf)
{
  LV_UNUSED(level);
  Serial.println(buf);
  Serial.flush();
}

// LVGL calls this function to retrieve elapsed time
uint32_t millis_cb(void)
{
  return millis();
}

// LVGL calls this function when a rendered image needs to copied to the display
void my_disp_flush(lv_display_t *disp, const lv_area_t *area, uint8_t *px_map)
{
  uint32_t w = lv_area_get_width(area);
  uint32_t h = lv_area_get_height(area);

  gfx->draw16bitRGBBitmap(area->x1, area->y1, (uint16_t *)px_map, w, h);

  lv_disp_flush_ready(disp);
}

// LVGL calls this function to read the touchpad
void my_touchpad_read(lv_indev_t *indev, lv_indev_data_t *data)
{
  // Update the touch data from the GT911 touch controller
  touchController.read();

  // If a touch is detected, update the LVGL data structure with the first point's coordinates.
  if (touchController.isTouched && touchController.touches > 0)
  {
    data->point.x = touchController.points[0].x;
    data->point.y = touchController.points[0].y;
    data->state = LV_INDEV_STATE_PRESSED; // Touch is pressed
  }
  else
  {
    data->state = LV_INDEV_STATE_RELEASED; // No touch detected
  }
}

void setup() {
  Serial.begin(115200);
  String LVGL_Arduino = String('V') + lv_version_major() + "." + lv_version_minor() + "." + lv_version_patch();
  Serial.println(LVGL_Arduino);
  if (psramFound()) {
    Serial.println("PSRAM found and initialized.");
  }
  // Init Display
  if (!gfx->begin())
  {
    Serial.println("gfx->begin() failed!");
    while (true)
    {
      /* no need to continue */
    }
  }
  gfx->setRotation(0);
  // Set the backlight of the screen to High intensity
  pinMode(GFX_BL, OUTPUT);
  digitalWrite(GFX_BL, HIGH);
  gfx->fillScreen(RGB565_BLACK);
  // Init touch device
  touchController.begin();
  touchController.setRotation(ROTATION_INVERTED); // Change as needed
  // init LVGL
  lv_init();
  // Set a tick source so that LVGL will know how much time elapsed
  lv_tick_set_cb(millis_cb);
  // register print function for debugging
#if LV_USE_LOG != 0
  lv_log_register_print_cb(my_print);
#endif
  screenWidth = gfx->width();
  screenHeight = gfx->height();
  bufSize = screenWidth * screenHeight;

  disp_draw_buf = (lv_color_t *)heap_caps_malloc(bufSize * 2, MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
  // if (!disp_draw_buf)
  // {
  //   // remove MALLOC_CAP_SPIRAM flag try again
  //   disp_draw_buf = (lv_color_t *)heap_caps_malloc(bufSize * 2, MALLOC_CAP_8BIT);
  // }

  if (!disp_draw_buf)
  {
    Serial.println("LVGL disp_draw_buf allocate failed!");
    while (true)
    {
      /* no need to continue */
    }
  }
  else
  {
    disp = lv_display_create(screenWidth, screenHeight);
    lv_display_set_flush_cb(disp, my_disp_flush);
    lv_display_set_buffers(disp, disp_draw_buf, NULL, bufSize * 2, LV_DISPLAY_RENDER_MODE_PARTIAL);

    // Create input device (touchpad of the JC4827W543)
    lv_indev_t *indev = lv_indev_create();
    lv_indev_set_type(indev, LV_INDEV_TYPE_POINTER);
    lv_indev_set_read_cb(indev, my_touchpad_read);

    // ZZE Studio generated code
    ui_init();
  }
  setupEncoder();
  Serial.printf("Free heap: %d\n", ESP.getFreeHeap());
  Serial.printf("Free PSRAM: %d\n", ESP.getFreePsram());
  Serial.println("Setup done");
  startWiFiConnection();
}

#define TIME_1MS_BY_1MS 1
#define TIME_10MS_BY_1MS 10
#define TIME_100MS_BY_1MS 100
#define TIME_1000MS_BY_1MS 1000

uint32_t g_ulSysTime1ms = 0;
uint32_t g_ulSysTime10ms = 0;
uint32_t g_ulSysTime100ms = 0;
uint32_t g_ulSysTime1000ms = 0;

void loop() {
  if ( (uint32_t) (millis() - g_ulSysTime1ms) > TIME_1MS_BY_1MS)
  {
    SysTimer1msCall(); // call every 10ms
    g_ulSysTime1ms = millis();
  }
  if ( (uint32_t) (millis() - g_ulSysTime10ms) > TIME_10MS_BY_1MS)
  {
    SysTimer10msCall(); // call every 10ms
    g_ulSysTime10ms = millis();
  }
  if ( (uint32_t) (millis() - g_ulSysTime100ms) > TIME_100MS_BY_1MS)
  {
    SysTimer100msCall(); // call every 100ms
    g_ulSysTime100ms = millis();
  }
  if ( (uint32_t) (millis() - g_ulSysTime1000ms) > TIME_1000MS_BY_1MS)
  {
    SysTimer1000msCall(); // call every 1000ms
    g_ulSysTime1000ms = millis();
  }
}

/*********************************************/
/*                  USER CODE                */
/*********************************************/

// Macro definitions
typedef enum {
  SYS_STATE_WIFI_CONNECTING,
  SYS_STATE_TIME_SYNCING,
  SYS_STATE_READY
} system_state_t;

typedef enum {
  MODE_NONE,
  MODE_CLOCK,
  MODE_COUNTDOWN,
  MODE_STOP_WATCH,
  MODE_MEME,
  MODE_CNT
} CURRENT_MODE;

#define MODE_FIRST MODE_CLOCK
#define MODE_LAST  (MODE_CNT - 1)

#define ENC_DEBOUNCE_TIME 20 // ms
// Variables declared
bool wifiConnected = false;
bool wifiConnecting = false;
uint8_t ubLastCLK = 0;
bool encSwLastState = HIGH;
bool encSwState = HIGH;
uint32_t encSwLastDebounceTime = 0;

const lv_img_dsc_t *digits[] = {
    &img_img_num0,
    &img_img_num1,
    &img_img_num2,
    &img_img_num3,
    &img_img_num4,
    &img_img_num5,
    &img_img_num6,
    &img_img_num7,
    &img_img_num8,
    &img_img_num9
};

system_state_t g_state = SYS_STATE_WIFI_CONNECTING;

// Timer Feature Logic
#define MAX_TIMER 2
#define COUNTDOWN_TIMER_INDEX 0
#define STOPWATCH_TIMER_INDEX 1
#define TIMER_FEATURE_MINUTE_INDEX 0
#define TIMER_FEATURE_SECOND_INDEX 1

typedef enum {
  TIMER_STOP,
  TIMER_CHANGE_MINUTE,
  TIMER_CHANGE_SECOND,
  TIMER_START,
};

uint8_t g_ubCurrentMode = MODE_NONE;
uint8_t g_aubTimerFeatures[MAX_TIMER][2] = {
  {0, 0}, // Timer 1: {Minutes, Seconds}
  {0, 0}  // Timer 2: {Minutes, Seconds}
};

uint8_t g_aubCurrentTimerState[MAX_TIMER] = {TIMER_STOP, TIMER_STOP};
// Clock Feature Logic
void updateClockTime(bool forceUpdate = false)
{
  // Implementation for updating clock time
  static int lastMinute = -1;

  time_t now;
  struct tm timeinfo;

  time(&now);
  localtime_r(&now, &timeinfo);

  if (timeinfo.tm_min != lastMinute || forceUpdate)
  {
    lastMinute = timeinfo.tm_min;

    if (g_ubCurrentMode == MODE_CLOCK)
    {
      UpdateClock(timeinfo.tm_hour, timeinfo.tm_min);
    }
  }
}
// Count Down Feature Logic
void CountDownTimerHandler()
{
  // Implementation for handling countdown timer logic
  // This function should be called every second when the countdown timer is running
  if (g_aubCurrentTimerState[COUNTDOWN_TIMER_INDEX] == TIMER_START)
  {
    uint8_t &minute = g_aubTimerFeatures[COUNTDOWN_TIMER_INDEX][TIMER_FEATURE_MINUTE_INDEX];
    uint8_t &second = g_aubTimerFeatures[COUNTDOWN_TIMER_INDEX][TIMER_FEATURE_SECOND_INDEX];

    if (second > 0)
    {
      second--;
    }
    else if (minute > 0)
    {
      minute--;
      second = 59;
    }
    else
    {
      // Timer has reached zero, stop it
      lv_obj_clear_flag(objects.img_icon_clock_mode, LV_OBJ_FLAG_HIDDEN);
      g_aubCurrentTimerState[COUNTDOWN_TIMER_INDEX] = TIMER_STOP;
      // You can add code here to trigger an alarm or notification when the timer finishes
    }
    if(g_ubCurrentMode == MODE_COUNTDOWN)
    {
      UpdateClock(minute, second);
    }
  }
}
// Top Watch Feature Logic
void TopWatchTimerHandler()
{
  // Implementation for handling stopwatch timer logic
  // This function should be called every second when the stopwatch timer is running
  if (g_aubCurrentTimerState[STOPWATCH_TIMER_INDEX] == TIMER_START)
  {
    uint8_t &minute = g_aubTimerFeatures[STOPWATCH_TIMER_INDEX][TIMER_FEATURE_MINUTE_INDEX];
    uint8_t &second = g_aubTimerFeatures[STOPWATCH_TIMER_INDEX][TIMER_FEATURE_SECOND_INDEX];

    if (second < 59)
    {
      second++;
    }
    else
    {
      minute++;
      second = 0;
    }

    if(minute > 99) // Assuming we want to limit the stopwatch to 99 minutes
    {
      minute = 0;
      second = 0;
      g_aubCurrentTimerState[STOPWATCH_TIMER_INDEX] = TIMER_STOP;
      // You can add code here to trigger an alarm or notification when the stopwatch reaches its limit
    }
    if(g_ubCurrentMode == MODE_STOP_WATCH)
    {
      UpdateClock(minute, second);
    }
  }
}
// Meme Feature Logic

// Dial Feature Logic
#define DIAL_TURN_LEFT 0
#define DIAL_TURN_RIGHT 1
#define DIAL_BUTTON_PRESS 2

void ProcessDial(uint8_t ubDialPos)
{
  // Process the dial position and update the display accordingly
  // This is a placeholder function and should be implemented based on the specific requirements of the dial feature
  switch (g_ubCurrentMode)
  {
    case MODE_CLOCK:
      // Handle dial input for clock mode
      break;
    case MODE_COUNTDOWN:
      // Handle dial input for countdown mode
      Serial.printf("Dial input for minute: %s\n", ubDialPos == DIAL_TURN_RIGHT ? "Turn Right" : (ubDialPos == DIAL_TURN_LEFT ? "Turn Left" : "Button Press"));
      if (g_aubCurrentTimerState[COUNTDOWN_TIMER_INDEX] == TIMER_CHANGE_MINUTE)
      {
        if (ubDialPos == DIAL_TURN_RIGHT)
        {
          g_aubTimerFeatures[COUNTDOWN_TIMER_INDEX][TIMER_FEATURE_MINUTE_INDEX]++;
          if (g_aubTimerFeatures[COUNTDOWN_TIMER_INDEX][TIMER_FEATURE_MINUTE_INDEX] > 99)
            g_aubTimerFeatures[COUNTDOWN_TIMER_INDEX][TIMER_FEATURE_MINUTE_INDEX] = 0;
        }
        else if (ubDialPos == DIAL_TURN_LEFT)
        {
          if (g_aubTimerFeatures[COUNTDOWN_TIMER_INDEX][TIMER_FEATURE_MINUTE_INDEX] == 0)
            g_aubTimerFeatures[COUNTDOWN_TIMER_INDEX][TIMER_FEATURE_MINUTE_INDEX] = 99;
          else
            g_aubTimerFeatures[COUNTDOWN_TIMER_INDEX][TIMER_FEATURE_MINUTE_INDEX]--;
        }
      }
      else if (g_aubCurrentTimerState[COUNTDOWN_TIMER_INDEX] == TIMER_CHANGE_SECOND)
      {
        if (ubDialPos == DIAL_TURN_RIGHT)
        {
          g_aubTimerFeatures[COUNTDOWN_TIMER_INDEX][TIMER_FEATURE_SECOND_INDEX]++;
          if (g_aubTimerFeatures[COUNTDOWN_TIMER_INDEX][TIMER_FEATURE_SECOND_INDEX] > 59)
            g_aubTimerFeatures[COUNTDOWN_TIMER_INDEX][TIMER_FEATURE_SECOND_INDEX] = 0;
        }
        else if (ubDialPos == DIAL_TURN_LEFT)
        {
          if (g_aubTimerFeatures[COUNTDOWN_TIMER_INDEX][TIMER_FEATURE_SECOND_INDEX] == 0)
            g_aubTimerFeatures[COUNTDOWN_TIMER_INDEX][TIMER_FEATURE_SECOND_INDEX] = 59;
          else
            g_aubTimerFeatures[COUNTDOWN_TIMER_INDEX][TIMER_FEATURE_SECOND_INDEX]--;
        }
      }
      if (ubDialPos == DIAL_BUTTON_PRESS)
      {
        // Toggle cursor position between minute and second
        if (g_aubCurrentTimerState[COUNTDOWN_TIMER_INDEX] == TIMER_STOP)
        {
          g_aubCurrentTimerState[COUNTDOWN_TIMER_INDEX] = TIMER_CHANGE_MINUTE;
          lv_obj_clear_flag(objects.box_indicator, LV_OBJ_FLAG_HIDDEN);
          lv_obj_clear_flag(objects.img_icon_clock_mode, LV_OBJ_FLAG_HIDDEN);
          lv_obj_set_pos(objects.box_indicator,  17, 213);
        }
        else if (g_aubCurrentTimerState[COUNTDOWN_TIMER_INDEX] == TIMER_CHANGE_MINUTE)
        {
          g_aubCurrentTimerState[COUNTDOWN_TIMER_INDEX] = TIMER_CHANGE_SECOND;
          lv_obj_set_pos(objects.box_indicator,  256, 213);
        }
        else if (g_aubCurrentTimerState[COUNTDOWN_TIMER_INDEX] == TIMER_CHANGE_SECOND)
        {
          g_aubCurrentTimerState[COUNTDOWN_TIMER_INDEX] = TIMER_START;
          lv_obj_add_flag(objects.box_indicator, LV_OBJ_FLAG_HIDDEN);
          // Start the countdown timer
        }
        else if(g_aubCurrentTimerState[COUNTDOWN_TIMER_INDEX] == TIMER_START)
        {
          g_aubCurrentTimerState[COUNTDOWN_TIMER_INDEX] = TIMER_STOP;
          lv_obj_clear_flag(objects.img_icon_clock_mode, LV_OBJ_FLAG_HIDDEN);
          lv_obj_add_flag(objects.box_indicator, LV_OBJ_FLAG_HIDDEN);
          // Stop the countdown timer
        }
      }
      UpdateClock(g_aubTimerFeatures[COUNTDOWN_TIMER_INDEX][TIMER_FEATURE_MINUTE_INDEX], g_aubTimerFeatures[COUNTDOWN_TIMER_INDEX][TIMER_FEATURE_SECOND_INDEX]);
      break;
    case MODE_STOP_WATCH:
      // Handle dial input for stopwatch mode
      if (ubDialPos == DIAL_BUTTON_PRESS)
      {
        if (g_aubCurrentTimerState[STOPWATCH_TIMER_INDEX] == TIMER_STOP)
        {
           g_aubTimerFeatures[STOPWATCH_TIMER_INDEX][TIMER_FEATURE_MINUTE_INDEX] = 0;
           g_aubTimerFeatures[STOPWATCH_TIMER_INDEX][TIMER_FEATURE_SECOND_INDEX] = 0;
          g_aubCurrentTimerState[STOPWATCH_TIMER_INDEX] = TIMER_START;
        }
        else
        {
          g_aubCurrentTimerState[STOPWATCH_TIMER_INDEX] = TIMER_STOP;
        }
      }
      break;
    case MODE_MEME:
      // Handle dial input for meme mode
      break;
    default:
      break;
  }
}

// Functions declared
void startWiFiConnection()
{
  if (wifiConnecting == true) return;
  wifiConnecting = true;
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  Serial.println("Start Connecting to WiFi...");
}

void handleWiFiConnection()
{
  if (!wifiConnecting) return;

  if (WiFi.status() == WL_CONNECTED)
  {
    wifiConnecting = false;
    wifiConnected = true;

    Serial.println("WiFi Connected!");

    // Start time synchronization
    startTimeSync();
    g_state = SYS_STATE_TIME_SYNCING;
  }
}


void startTimeSync()
{
  configTime(GMT_OFFSET_SEC, DAYLIGHT_OFFSET_SEC, NTP_SERVER);
  Serial.println("Start NTP sync...");
}

void handleTimeSync()
{
  static uint16_t uwTimeOut = 1000; 
  if (g_state != SYS_STATE_TIME_SYNCING) return;

  struct tm timeinfo;
  if (getLocalTime(&timeinfo, 10))
  {
    Serial.println("Time synced!");

    g_state = SYS_STATE_READY;

    // Load clock screen
    g_ubCurrentMode = MODE_CLOCK;
    UpdateClock(timeinfo.tm_hour, timeinfo.tm_min);
    lv_scr_load_anim(objects.screen_clock_mode, LV_SCR_LOAD_ANIM_NONE, 200, 0, false);
  }
  uwTimeOut--;
  if (uwTimeOut == 0)
  {
    Serial.println("Time sync timeout - Skip");

    g_state = SYS_STATE_READY;
    // Load clock screen
    g_ubCurrentMode = MODE_CLOCK;
    UpdateClock(timeinfo.tm_hour, timeinfo.tm_min);
    lv_scr_load_anim(objects.screen_clock_mode, LV_SCR_LOAD_ANIM_NONE, 200, 0, false);
  }
}

void UpdateClock(uint8_t hour, uint8_t minute) {
    // Update hour digits
    lv_image_set_src(objects.img_num_pos1, digits[hour / 10]);
    lv_image_set_src(objects.img_num_pos2, digits[hour % 10]);

    // Update minute digits
    lv_image_set_src(objects.img_num_pos3, digits[minute / 10]);
    lv_image_set_src(objects.img_num_pos4, digits[minute % 10]);
}

void setupEncoder() 
{ 
  pinMode(ENC_CLK, INPUT_PULLUP); 
  pinMode(ENC_DT, INPUT_PULLUP); 
  pinMode(ENC_SW, INPUT_PULLUP); 
  ubLastCLK = digitalRead(ENC_CLK); 
}

void handleEncoder()
{
  uint8_t ubCurrentCLK = digitalRead(ENC_CLK);

  if (ubCurrentCLK != ubLastCLK && ubCurrentCLK == LOW)
  {
    if (digitalRead(ENC_DT) != ubCurrentCLK)
    {
      // Turn right
      ProcessDial(DIAL_TURN_RIGHT);
    }
    else
    {
      // Turn left
      ProcessDial(DIAL_TURN_LEFT);
    }
  }

  ubLastCLK = ubCurrentCLK;

  // Handle encoder switch with debounce
  int reading = digitalRead(ENC_SW);

  if (reading != encSwLastState)
  {
    encSwLastDebounceTime = millis();
  }

  if ((millis() - encSwLastDebounceTime) > ENC_DEBOUNCE_TIME)
  {
    if (reading != encSwState)
    {
      encSwState = reading;

      if (encSwState == LOW) // nhấn (active LOW)
      {
        ProcessDial(DIAL_BUTTON_PRESS);
      }
    }
  }

  encSwLastState = reading;
}

void initModes()
{
  lv_obj_clear_flag(objects.img_icon_clock_mode, LV_OBJ_FLAG_HIDDEN);
  // Initialize modes if needed
  switch (g_ubCurrentMode)
  {
    case MODE_CLOCK:
      lv_image_set_src(objects.img_icon_clock_mode, &img_clock_100px);
      lv_scr_load_anim(objects.screen_clock_mode, LV_SCR_LOAD_ANIM_NONE, 200, 0, false);
      updateClockTime(true); // Force update clock time when switching to clock mode
      break;
    case MODE_COUNTDOWN:
      lv_image_set_src(objects.img_icon_clock_mode, &img_countdown_96px);
      lv_scr_load_anim(objects.screen_clock_mode, LV_SCR_LOAD_ANIM_NONE, 200, 0, false);

      // g_aubTimerFeatures[COUNTDOWN_TIMER_INDEX][TIMER_FEATURE_MINUTE_INDEX] = 0;
      // g_aubTimerFeatures[COUNTDOWN_TIMER_INDEX][TIMER_FEATURE_SECOND_INDEX] = 0;
      // g_aubCurrentTimerState[COUNTDOWN_TIMER_INDEX] = TIMER_STOP;
      UpdateClock(g_aubTimerFeatures[COUNTDOWN_TIMER_INDEX][TIMER_FEATURE_MINUTE_INDEX], g_aubTimerFeatures[COUNTDOWN_TIMER_INDEX][TIMER_FEATURE_SECOND_INDEX]);
      break;
    case MODE_STOP_WATCH:
      lv_image_set_src(objects.img_icon_clock_mode, &img_stopwatch_100px);
      lv_scr_load_anim(objects.screen_clock_mode, LV_SCR_LOAD_ANIM_NONE, 200, 0, false);

      // g_aubTimerFeatures[STOPWATCH_TIMER_INDEX][TIMER_FEATURE_MINUTE_INDEX] = 0;
      // g_aubTimerFeatures[STOPWATCH_TIMER_INDEX][TIMER_FEATURE_SECOND_INDEX] = 0;
      // g_aubCurrentTimerState[STOPWATCH_TIMER_INDEX] = TIMER_STOP;
      UpdateClock(g_aubTimerFeatures[STOPWATCH_TIMER_INDEX][TIMER_FEATURE_MINUTE_INDEX], g_aubTimerFeatures[STOPWATCH_TIMER_INDEX][TIMER_FEATURE_SECOND_INDEX]);
      break;
    case MODE_MEME:
      lv_scr_load_anim(objects.screen_meme_mode, LV_SCR_LOAD_ANIM_NONE, 200, 0, false);
      break;
    default:
      break;
  }
}

// Event callback functions
void action_btn_left_event_callback(lv_event_t * e)
{
  if (g_ubCurrentMode <= MODE_FIRST)
    g_ubCurrentMode = MODE_LAST;
  else
    g_ubCurrentMode--;
  initModes();
}

void action_btn_right_event_callback(lv_event_t * e)
{
  if (g_ubCurrentMode >= MODE_LAST)
    g_ubCurrentMode = MODE_FIRST;
  else
    g_ubCurrentMode++;
  initModes();
}

void action_btn_skip_event_callback(lv_event_t * e)
{
  Serial.println("Skip Time synced!");
  g_state = SYS_STATE_READY;
  // Load clock screen
  g_ubCurrentMode = MODE_CLOCK;
  updateClockTime(true); // Force update clock time when skipping time sync
  lv_scr_load_anim(objects.screen_clock_mode, LV_SCR_LOAD_ANIM_NONE, 200, 0, false);
}

void SysTimer1msCall(void)
{
  // Call any functions that need to be called every 1ms here
  handleEncoder();
}

void SysTimer10msCall(void)
{
  // Call any functions that need to be called every 10ms here
  lv_task_handler(); /* let the GUI do its work */
}

void SysTimer100msCall(void)
{
  static uint8_t ubCount500ms = 0;
  // Call any functions that need to be called every 100ms here
  handleWiFiConnection();
  handleTimeSync();
  
  ubCount500ms++;
  if (ubCount500ms >= 5) // Every 500ms
  {
    ubCount500ms = 0;
    // You can add code here to handle tasks that need to be executed every 500ms
    if((g_ubCurrentMode == MODE_COUNTDOWN && g_aubCurrentTimerState[COUNTDOWN_TIMER_INDEX] == TIMER_START)
    || (g_ubCurrentMode == MODE_STOP_WATCH && g_aubCurrentTimerState[STOPWATCH_TIMER_INDEX] == TIMER_START))
    {
      if (lv_obj_has_flag(objects.img_icon_clock_mode, LV_OBJ_FLAG_HIDDEN))
      {
        lv_obj_clear_flag(objects.img_icon_clock_mode, LV_OBJ_FLAG_HIDDEN);
      }
      else
      {
        lv_obj_add_flag(objects.img_icon_clock_mode, LV_OBJ_FLAG_HIDDEN);
      }
    }
  }
}

void SysTimer1000msCall(void)
{
  // Call any functions that need to be called every 1000ms here
  if (g_state == SYS_STATE_READY)
  {
    updateClockTime();
  }
  CountDownTimerHandler();
  TopWatchTimerHandler();
}