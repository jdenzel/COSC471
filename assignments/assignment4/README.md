There are 2 lines of code that were changed to get 8 control points instead of the default 4. 
 
- if (control_points.size() == 8)  
- event == cv::EVENT_LBUTTONDOWN && control_points.size() < 8 
 
Changing the size integer for both of these lines will change how many points you want on the app. If I wanted only 6 points then i would change the 8 to 6 for both lines