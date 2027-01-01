
   // oledText[] related defines for 64x128 screen
   // This can only be single column so the multicolumn values are required, but are ignored

   #define SCREEN_MAX_LINES 12

   // these should be multiples of 5
   #define SCREEN_MAX_LINES_IN_MENU 10 
   // #define SCREEN_MAX_COUNT_IN_SINGLE_COLUMN_MENU 10
   #define SCREEN_MAX_COUNT_IN_DOUBLE_COLUMN_MENU 20
   #define SCREEN_MAX_COUNT_IN_TRIPLE_COLUMN_MENU 30
   
   #define SCREEN_LINE_MENU_OPTIONS 12 // line command description is on
   #define SCREEN_LINE_MENU_OPTIONS_SCROLL true
   #define SCREEN_MAX_COLUMNS 1 // too narrow for 2 or 3 columns

   #define SCREEN_LINE_APP_NAME 0
   // #define SCREEN_LINE_VERSION 9

   #define SCREEN_LINE_TITLE 0

   #define SCREEN_LINE_STATUS 1
   #define SCREEN_LINE_SUB_STATUS 2
   #define SCREEN_LINE_SUB_SUB_STATUS 3
   #define SCREEN_LINE_STATUS_FAIL 3
   #define SCREEN_LINE_PROGRESS_DOTS 3

   #define SCREEN_LINE_SSIDS_LISTED 11

   #define SCREEN_LINE_QUESTION 1
   #define SCREEN_LINE_QUESTION_ENTRY 3

   #define SCREEN_LINE_ENTRY_QUESTION 0
   #define SCREEN_LINE_ENTRY 1

   #define SCREEN_USE_LARGE_FONT_FOR_PASSWORD false   

   // ------------------------------ //
   #define SCREEN_WIDTH 64
   #define SCREEN_HEIGHT 128

   // note: these are all the text left base positions (with exceptions noted)

   #define SCREEN_X_THROTTLE_NO 2
   #define SCREEN_Y_THROTTLE_NO 15

   #define SCREEN_X_LOCOS 9
   #if USE_LARGER_FONT_FOR_LOCOS
      #define SCREEN_Y_LOCOS 18
   #else
      #define SCREEN_Y_LOCOS 11
   #endif

   #define SCREEN_X_POWER 1
   #define SCREEN_Y_POWER 108

   #define SCREEN_X_HEARTBEAT 14
   #define SCREEN_Y_HEARTBEAT 109

   #define SCREEN_X_DIRECTION 20
   #define SCREEN_X_SPEED 56

   #define SCREEN_FUNCTION_ROWS 2
   #define SCREEN_X_FUNCTIONS 0
   #if USE_LARGER_FONT_FOR_LOCOS
      #define SCREEN_Y_FUNCTIONS 20
      #define SCREEN_Y_SPEED 61
      #define SCREEN_Y_DIRECTION 77
   #else
      #define SCREEN_Y_FUNCTIONS 15
      #define SCREEN_Y_SPEED 59
      #define SCREEN_Y_DIRECTION 74
   #endif

   #define SCREEN_X_NEXT_THROTTLE 55
   #define SCREEN_Y_NEXT_THROTTLE 87
   #define SCREEN_X_NEXT_THROTTLE_SPEED_AND_DIRECTION 32
   #define SCREEN_Y_NEXT_THROTTLE_SPEED_AND_DIRECTION 98

   #define SCREEN_X_BATTERY 60  // right bottom, not left bottom
   #define SCREEN_Y_BATTERY 109

   #define SCREEN_X_VERSION 0
   #define SCREEN_Y_VERSION 109

   #define SCREEN_X_SPEED_STEP_MULTIPLIER 1
   #define SCREEN_Y_SPEED_STEP_MULTIPLIER 98

   #define SCREEN_X_GUEST_MODE 1
   #define SCREEN_Y_GUEST_MODE 88

   #define SCREEN_OLED_ARRAY_ALWAYS_TRIM true
   // start points
   #define SCREEN_X_OLED_ARRAY 0
   #define SCREEN_Y_OLED_ARRAY 10
   #define SCREEN_Y_OLED_ARRAY_1_COLUMN_INCREMENT 64
   #define SCREEN_Y_OLED_ARRAY_2_COLUMN_INCREMENT 32 // not used
   #define SCREEN_Y_OLED_ARRAY_3_COLUMN_INCREMENT 16 // not used
   #define SCREEN_OLED_ARRAY_1_COLUMN_MAX_ROWS 12
   #define SCREEN_OLED_ARRAY_2_COLUMN_MAX_ROWS 24  // not used
   #define SCREEN_OLED_ARRAY_3_COLUMN_MAX_ROWS 36  // not used
   #define SCREEN_OLED_ARRAY_1_COLUMN_TRIM_AT 15
   #define SCREEN_OLED_ARRAY_2_COLUMN_TRIM_AT 6 // not used
   #define SCREEN_OLED_ARRAY_3_COLUMN_TRIM_AT 4 // not used

   #define SCREEN_X_TOP_LINE 0
   #define SCREEN_Y_TOP_LINE 11
   #define SCREEN_X_BOTTOM_LINE 0
   #define SCREEN_Y_BOTTOM_LINE 111