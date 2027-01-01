
   // oledText[] related defines for 128x64 screen
   
   #define SCREEN_MAX_LINES 6

   // these should be multiples of 5
   #define SCREEN_MAX_LINES_IN_MENU 5
   // #define SCREEN_MAX_COUNT_IN_SINGLE_COLUMN_MENU 5
   #define SCREEN_MAX_COUNT_IN_DOUBLE_COLUMN_MENU 10
   #define SCREEN_MAX_COUNT_IN_TRIPLE_COLUMN_MENU 15
   
   #define SCREEN_LINE_MENU_OPTIONS 6 // line for the command description is on
   #define SCREEN_LINE_MENU_OPTIONS_SCROLL false
   #define SCREEN_MAX_COLUMNS 3

   #define SCREEN_LINE_APP_NAME 0
   // #define SCREEN_LINE_VERSION 7

   #define SCREEN_LINE_TITLE 0

   #define SCREEN_LINE_STATUS 1
   #define SCREEN_LINE_SUB_STATUS 2
   #define SCREEN_LINE_SUB_SUB_STATUS 3
   #define SCREEN_LINE_STATUS_FAIL 3
   #define SCREEN_LINE_PROGRESS_DOTS 3

   #define SCREEN_LINE_SSIDS_LISTED 10

   #define SCREEN_LINE_QUESTION 1
   #define SCREEN_LINE_QUESTION_ENTRY 3

   #define SCREEN_LINE_ENTRY_QUESTION 0
   #define SCREEN_LINE_ENTRY 5

   #define SCREEN_USE_LARGE_FONT_FOR_PASSWORD true
   
   // ------------------------------ //
   #define SCREEN_WIDTH 128
   #define SCREEN_HEIGHT 64

   // note: these are all the text left base positions (with exceptions noted)

   #define SCREEN_X_THROTTLE_NO 2
   #define SCREEN_Y_THROTTLE_NO 15

   #define SCREEN_X_LOCOS 9
   #if USE_LARGER_FONT_FOR_LOCOS
      #define SCREEN_Y_LOCOS 13
   #else
      #define SCREEN_Y_LOCOS 11
   #endif

   #define SCREEN_X_POWER 1
   #define SCREEN_Y_POWER 48

   #define SCREEN_X_HEARTBEAT 14
   #define SCREEN_Y_HEARTBEAT 49

   #define SCREEN_X_DIRECTION 79
   #define SCREEN_X_SPEED 77

   #define SCREEN_FUNCTION_ROWS 1
   #define SCREEN_X_FUNCTIONS 12
   #if USE_LARGER_FONT_FOR_LOCOS
      #define SCREEN_Y_FUNCTIONS 15
      #define SCREEN_Y_SPEED 46
      #define SCREEN_Y_DIRECTION 38
   #else
      #define SCREEN_Y_FUNCTIONS 13
      #define SCREEN_Y_SPEED 45
      #define SCREEN_Y_DIRECTION 36
   #endif

   #define SCREEN_X_NEXT_THROTTLE 119
   #define SCREEN_Y_NEXT_THROTTLE 38
   #define SCREEN_X_NEXT_THROTTLE_SPEED_AND_DIRECTION 97
   #define SCREEN_Y_NEXT_THROTTLE_SPEED_AND_DIRECTION 48

   #define SCREEN_X_BATTERY 120  // right bottom, not left bottom
   #define SCREEN_Y_BATTERY 11

   #define SCREEN_X_VERSION 64
   #define SCREEN_Y_VERSION 10

   #define SCREEN_X_SPEED_STEP_MULTIPLIER 1
   #define SCREEN_Y_SPEED_STEP_MULTIPLIER 38

   #define SCREEN_X_GUEST_MODE 1
   #define SCREEN_Y_GUEST_MODE 30

   #define SCREEN_OLED_ARRAY_ALWAYS_TRIM false
   // start points
   #define SCREEN_X_OLED_ARRAY 0
   #define SCREEN_Y_OLED_ARRAY 10
   #define SCREEN_Y_OLED_ARRAY_1_COLUMN_INCREMENT 128
   #define SCREEN_Y_OLED_ARRAY_2_COLUMN_INCREMENT 64
   #define SCREEN_Y_OLED_ARRAY_3_COLUMN_INCREMENT 42
   #define SCREEN_OLED_ARRAY_1_COLUMN_MAX_ROWS 6
   #define SCREEN_OLED_ARRAY_2_COLUMN_MAX_ROWS 12
   #define SCREEN_OLED_ARRAY_3_COLUMN_MAX_ROWS 18
   #define SCREEN_OLED_ARRAY_1_COLUMN_TRIM_AT 26
   #define SCREEN_OLED_ARRAY_2_COLUMN_TRIM_AT 11
   #define SCREEN_OLED_ARRAY_3_COLUMN_TRIM_AT 8

   #define SCREEN_X_TOP_LINE 0
   #define SCREEN_Y_TOP_LINE 11
   #define SCREEN_X_BOTTOM_LINE 0
   #define SCREEN_Y_BOTTOM_LINE 51
