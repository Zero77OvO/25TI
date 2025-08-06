'''
    Please read README.md first
    @author neucrack & lxowalle
    @license MIT
'''


from maix import camera, display, image, time, app, touchscreen,nn
from collections import deque
import cv2
import numpy as np
from Usart import Usart1
import datetime,os
import math

# from UI import UI,blobs_mode

iRGB = lambda r, g, b: image.Color.from_rgb(r, g, b)
# 80 fps or 60fps
cam = camera.Camera(320, 320)
disp = display.Display()
ts = touchscreen.TouchScreen()
detector = nn.YOLOv5(model="/root/models/yolov5s.mud")   


CAM_WIDTH = 320
CAM_HEIGHT = 320

radius = 5

# def get_avg_hsv_around_click(image, click_x, click_y, radius=5):


#     # 将图像从BGR转换为HSV颜色空间
#     hsv_image = cv2.cvtColor(image, cv2.COLOR_BGR2HSV)
    
#     # 定义感兴趣区域(ROI)的边界
#     height, width = hsv_image.shape[:2]
#     x1_hsv = max(0, click_x - radius)
#     x2_hsv  = min(width, click_x + radius + 1)
#     y1_hsv  = max(0, click_y - radius)
#     y2_hsv  = min(height, click_y + radius + 1)
    
#     # 提取ROI区域
#     roi = hsv_image[y1_hsv:y2_hsv, x1_hsv:x2_hsv]
    
#     # 计算HSV各通道的均值
#     avg_hsv = cv2.mean(roi)[:3]
    
#     print(f"H: {avg_hsv[0]:.2f}, S: {avg_hsv[1]:.2f}, V: {avg_hsv[2]:.2f}")



def collect_threshold_LAB(img, x, y):
    x, y = image.resize_map_pos_reverse(img.width(), img.height(), disp.width(), disp.height(), image.Fit.FIT_CONTAIN, x, y)
    # 获取图像的宽度和高度
    img_width = img.width()
    img_height = img.height()
    
    img_rec = image.image2cv(img, False, False).copy()
    
    hsv_image = cv2.cvtColor(img_rec, cv2.COLOR_BGR2HSV)
    # 确保 ROI 不会超出图像边界
    x1 = max(0, x - radius)          # 左边界不能 < 0
    y1 = max(0, y - radius)          # 上边界不能 < 0
    x2 = min(img_width, x + radius)  # 右边界不能 > 图像宽度
    y2 = min(img_height, y + radius) # 下边界不能 > 图像高度
    
    # 计算 ROI 的宽度和高度
    roi_width = x2 - x1
    roi_height = y2 - y1
    
    # 如果 ROI 无效（如 x/y 超出图像范围），返回默认阈值或报错
    if roi_width <= 0 or roi_height <= 0:
        print("Error: ROI is outside the image!")
        return (0, 100, -128, 127, -128, 127)  # 返回一个默认的 LAB 阈值
    
    ROI = (x1, y1, roi_width, roi_height)
    
    Statistics = img.get_statistics(roi=ROI)
    
    thresholds = (
        Statistics.l_mode() - 20, Statistics.l_mode() + 20,
        Statistics.a_mode() - 20, Statistics.a_mode() + 20,
        Statistics.b_mode() - 20, Statistics.b_mode() + 20
    )
    
    # print(x, y)
    img.draw_rect(x1, y1, roi_width, roi_height, color=image.COLOR_GREEN, thickness=2)
    # print(thresholds)
    
    


    
    # 提取ROI区域
    roi = hsv_image[y1:y2, x1:x2]
    
    # 计算HSV各通道的均值
    avg_hsv = cv2.mean(roi)[:3]
    
    print(f"H: {avg_hsv[0]:.2f}, S: {avg_hsv[1]:.2f}, V: {avg_hsv[2]:.2f}")
    
    return thresholds


def is_in_button(x, y, btn_pos):
    return btn_pos[0] < x < btn_pos[0] + btn_pos[2] and btn_pos[1] < y < btn_pos[1] + btn_pos[3]


# points = deque()


    
    
    


    
#     while mode == 3:

# 阈值距离
THRESHOLD_DISTANCE = 12 

qipan = [0] * 9

def euclidean_distance(x1, y1, x2, y2):
    return ((x1 - x2) ** 2 + (y1 - y2) ** 2) ** 0.5



def compare_coordinates(x_black, y_black, coordinates):
    for key, (x, y) in coordinates.items():
        distance = euclidean_distance(x_black, y_black, x, y)
        if distance <= THRESHOLD_DISTANCE:
            # print(f"Black piece is close to point {key} with distance {distance}")
            return key  # 返回贴合的标志
    return None


def is_coordinate_near(existing_coords, new_coord, threshold=10):
    """
    检查新坐标是否与已有坐标相近。
    threshold: 距离阈值，当距离小于该值时，认为坐标相近。
    """
    for coord in existing_coords:
        distance = math.sqrt((coord[0] - new_coord[0]) ** 2 + (coord[1] - new_coord[1]) ** 2)
        if distance < threshold:
            return True
    return False
          





move_flag = 1
flag_uart6_y = 0
flag_uart3_x = 0
step_move = 0
x = 0.0
y = 0.0
initialized = 0
angle_step = math.pi/2/100  # Divide 1/4 circle into 100 small segments
current_angle = 0
segment = 0  # Current quarter-circle segment (0-3)

# x1 is to the right, y0 is down

def draw_circular(r):
    global move_flag, step_move, initialized, current_angle, segment, x, y, flag_uart3_x, flag_uart6_y
    
    if move_flag == 1:
        # 
        if step_move == 0 and not initialized:
            current_angle = 0
            segment = 1
            initialized = 1
            step_move = 1
            
            x = r * math.cos(current_angle)
            dir_x = 1 if x > 0 else 0
            Emm_V50_Pos_Control(Usart1, dir_x, 20, int(abs(current_motor_x)))
            time.sleep_ms(100)
            
            flag_uart3_x = flag_uart6_y = 1
        
        elif step_move == 1:
            if flag_uart3_x and flag_uart6_y:  # Wait for previous segment to complete
                flag_uart3_x = 0
                flag_uart6_y = 0
                
                x = r * math.cos(current_angle)
                dir_x = 1 if x > 0 else 0
                Emm_V50_Pos_Control(Usart1, dir_x, 20, int(abs(current_motor_x)))
                time.sleep_ms(1)
                
                y = r * math.sin(current_angle)
                dir_y = 0 if y > 0 else 1
                Emm_V50_Pos_Control(Usart1, dir_y, 20, int(abs(current_motor_x)))
                time.sleep_ms(1)
                
                current_angle += angle_step
                
                # Current quarter-circle completed
                if segment == 1:
                    if current_angle >= math.pi/2:
                        segment += 1
                elif segment == 2:
                    if current_angle >= math.pi*1.0:
                        segment += 1
                elif segment == 3:
                    if current_angle >= math.pi*3/2:
                        segment += 1
                elif segment == 4:
                    if current_angle >= math.pi*2.0:
                        step_move = 2
        
        elif step_move == 2:
            if flag_uart3_x and flag_uart6_y:
                move_flag = 1
                step_move = 0
                initialized = 0
                choice_topic = 77
                segment = 1




stop_x = False
stop_y = False
target_abs_x = 0
target_abs_y = 0
error = 0
current_abs_x = 0
current_abs_y = 0
initialized_line = False
current_x = 0
current_y = 0




def point_to_point(target_x, target_y):
    global stop_x, stop_y, target_abs_x, target_abs_y, error
    global current_abs_x, current_abs_y, initialized_line, current_x, current_y
    
    if not initialized_line:
        initialized_line = True
        stop_x = stop_y = False
        
        
        dir_x = 1 if target_x > 0 else 0
        dir_y = 1 if target_y > 0 else 0
        

        target_abs_x = abs(target_x)
        target_abs_y = abs(target_y)
    
    if target_x == 0 and target_y == 0:
        return
    
 
    error = 0
    current_abs_x = 0
    current_abs_y = 0
    
    
    if target_abs_x >= target_abs_y and not stop_x:
        
        while current_abs_x < target_abs_x or current_abs_y < target_abs_y:
            
            step_x = 1
            current_abs_x += step_x
            if current_abs_x >= target_abs_x:
                stop_x = True
            
            
            error += 2 * target_abs_y
          
            step_y = 0
            if error > target_abs_x:
                step_y = 1
                current_abs_y += step_y
                if current_abs_y >= target_abs_y:
                    stop_y = True
                error -= 2 * target_abs_x
            
          
            if step_x > 0:

                time.sleep_ms(1)
                # Emm_V50_Pos_Control(Usart1,dir_x,20,current_abs_x)
                pass
            
            if step_y > 0:
                
                time.sleep_ms(1)
                # Emm_V50_Pos_Control(Usart2,dir_y,20,current_abs_y)
                
                pass
    
    elif target_abs_y >= target_abs_x and not stop_y:
    
        while current_abs_x < target_abs_x or current_abs_y < target_abs_y:
        
            step_y = 1
            current_abs_y += step_y
            if current_abs_y >= target_abs_y:
                stop_y = True
            
           
            error += 2 * target_abs_x
            
            step_x = 0
            if error > target_abs_y:
                step_x = 1
                current_abs_x += step_x
                if current_abs_x >= target_abs_x:
                    stop_x = True
                error -= 2 * target_abs_y
            
            
            if step_y > 0:

                time.sleep_ms(1)
                # Emm_V50_Pos_Control(Usart2,dir_y,20,current_abs_y)
                pass
            
     
            if step_x > 0:
                
                time.sleep_ms(1)
                # Emm_V50_Pos_Control(Usart1,dir_x,20,current_abs_x)
                pass
    
    if stop_x or stop_y:
        # choice_topic = 0
        initialized_line = False



# 常量
MAX_CUSTOM_POINTS = 1000
PI = math.pi

# 预定义的点集 (直接使用元组列表)
predefined_points = [
    (472, 392),
    (448, 416),
    (424, 440),
    (400, 464),
    (376, 488),
    (1336, 56),
    (1304, 56),
]
predefined_point_count = len(predefined_points)

# 全局变量
custom_points = [(0, 0)] * MAX_CUSTOM_POINTS  # 使用元组存储点
custom_point_count = 0
custom_shape_index = 0
custom_initialized = False
custom_last_x = 0.0
custom_last_y = 0.0
move_flag = 1
step_move = 0
choice_topic = 0

def init_custom_polygon_1():
    global custom_point_count, custom_points
    
    custom_point_count = predefined_point_count
    
    
    custom_points[:predefined_point_count] = predefined_points[:predefined_point_count]
    

def init_heart_shape(r):
    
    global custom_point_count, custom_points
    
    custom_point_count = 0
    t = 0.0
    while t <= 2 * PI and custom_point_count < MAX_CUSTOM_POINTS:
        x = r * 16 * math.pow(math.sin(t), 3)
        y = -r * (13 * math.cos(t) - 5 * math.cos(2 * t) - 
                 2 * math.cos(3 * t) - math.cos(4 * t))
        
        custom_points[custom_point_count] = (x / 20.0, y / 20.0)
        custom_point_count += 1
        t += 0.1

def init_wave_shape(amplitude, length, cycles):
    global custom_point_count, custom_points
    
    custom_point_count = 0
    step = 1.0
    x = 0.0
    while x <= length and custom_point_count < MAX_CUSTOM_POINTS:
        y = amplitude * math.sin((2 * PI * cycles * x) / length)
        custom_points[custom_point_count] = (x, y)
        custom_point_count += 1
        x += step

def draw_custom_shape():
    
    global custom_shape_index, custom_initialized, custom_last_x, custom_last_y
    global move_flag, step_move, choice_topic
    
    if move_flag == 1:
        if step_move == 0 and not custom_initialized:
            # Initialization state
            custom_initialized = True
            step_move = 1
            custom_shape_index = 0
            custom_last_x = 0.0
            custom_last_y = 0.0
            
            init_custom_polygon_1()
        
        elif step_move == 1:
            if custom_shape_index < custom_point_count:
                dx = custom_points[custom_shape_index].x - custom_last_x
                dy = custom_points[custom_shape_index].y - custom_last_y
                
                point_to_point(round(dx), round(dy))
                
                custom_last_x = custom_points[custom_shape_index].x
                custom_last_y = custom_points[custom_shape_index].y
                
                custom_shape_index += 1
            else:
                step_move = 2
        
        elif step_move == 2:
            move_flag = 0
            step_move = 0
            custom_initialized = False
            custom_shape_index = 0
            choice_topic = 1





def opencv_ops_dir():
    
    img = cam.read()
    img_rec = image.image2cv(img, False, False).copy()

    # hsv = cv2.cvtColor(img_rec, cv2.COLOR_RGB2HSV)
    
    gray_rec = cv2.cvtColor(img_rec, cv2.COLOR_RGB2GRAY)

    blur = cv2.GaussianBlur(gray_rec, (5, 5), 0)           # 高斯模糊
    _, binary = cv2.threshold(blur, 0, 255, cv2.THRESH_BINARY | cv2.THRESH_OTSU)  # 二值化
    invert = cv2.bitwise_not(binary)                   # 反色

   
    contours, _ = cv2.findContours(invert, cv2.RETR_EXTERNAL, cv2.CHAIN_APPROX_SIMPLE)

    if len(contours) > 0:
        largest_contour = max(contours, key=cv2.contourArea)
        
        # 多边形逼近和凸包
        epsilon = 0.03 * cv2.arcLength(largest_contour, True)
        poly = cv2.approxPolyDP(largest_contour, epsilon, True)
        hull = cv2.convexHull(poly)  # 计算凸包
        
        approx = cv2.approxPolyDP(largest_contour, epsilon, True)
        num_vertices = len(approx)
        
        if num_vertices == 4 :

    
            cv2.polylines(img_rec, [hull], True, (0, 255, 0), 2)
            for point in hull:
                cv2.circle(img_rec, tuple(point[0]), 5, (0, 0, 255), 2)

            # --- 计算中心点 ---
            # 方法 1：对角线的交点（适用于矩形）
            if len(hull) == 4:  
                # 提取四个角点
                pts = hull.reshape(-1, 2) 
                center_x = int((pts[0][0] + pts[2][0]) / 2)
                center_y = int((pts[0][1] + pts[2][1]) / 2)
                center = (center_x, center_y)
            else:
                # 方法 2：所有点的平均值（适用于任意凸包）
                pts = hull.reshape(-1, 2)
                center_x = int(np.mean(pts[:, 0]))
                center_y = int(np.mean(pts[:, 1]))
                center = (center_x, center_y)
                

            Usart1_send(center_x,center_y,1)
           
            cv2.circle(img_rec, center, 3, (255, 180, 255), -1) 

    # lower_blue = np.array([90, 50, 50])  
    # upper_blue = np.array([130, 255, 255]) 

    # lower_blue2 = np.array([0, 0, 200])  
    # upper_blue2 = np.array([10, 30, 255]) 
     
    #  # 蓝紫色
    # mask_blue1 = cv2.inRange(hsv, lower_blue, upper_blue)
    # mask_blue2 = cv2.inRange(hsv, lower_blue2, upper_blue2)
    # mask_blue = cv2.bitwise_or(mask_blue1, mask_blue2)
       
    # # kernel = cv2.getStructuringElement(cv2.MORPH_RECT, (3, 3))
    
    # # mask_blue = cv2.morphologyEx(mask_blue, cv2.MORPH_OPEN, kernel)
    
    # def get_center(mask):
    #     contours, _ = cv2.findContours(mask, cv2.RETR_EXTERNAL, cv2.CHAIN_APPROX_SIMPLE)
    #     if contours:
    #         largest = max(contours, key=cv2.contourArea)
    #         M = cv2.moments(largest)
    #         if M["m00"] > 0:
    #             return (int(M["m10"] / M["m00"]), int(M["m01"] / M["m00"]))
    #     return None
    
    #     # 标记红/绿中心点
    # blue_center = get_center(mask_blue)

    # if blue_center:
    #     cv2.circle(img_rec, blue_center, 3, (255, 128, 0), 2)  



    img_show = image.cv2image(img_rec, False, False)

    disp.show(img_show)
    


def opencv_ops(img):
    # 1. 图像预处理
    
    img_rec = image.image2cv(img, False, False).copy()

    
    gray_rec = cv2.cvtColor(img_rec, cv2.COLOR_RGB2GRAY)

    blur = cv2.GaussianBlur(gray_rec, (5, 5), 0)           # 高斯模糊
    _, binary = cv2.threshold(blur, 0, 255, cv2.THRESH_BINARY | cv2.THRESH_OTSU)  # 二值化
    invert = cv2.bitwise_not(binary)                   # 反色

    # 2. 轮廓检测与凸包计算
    contours, _ = cv2.findContours(invert, cv2.RETR_EXTERNAL, cv2.CHAIN_APPROX_SIMPLE)

    if len(contours) > 0:
        # 找到最大轮廓
        largest_contour = max(contours, key=cv2.contourArea)
        
        # 多边形逼近和凸包
        epsilon = 0.03 * cv2.arcLength(largest_contour, True)
        poly = cv2.approxPolyDP(largest_contour, epsilon, True)
        hull = cv2.convexHull(poly)  # 计算凸包
        
        approx = cv2.approxPolyDP(largest_contour, epsilon, True)
        num_vertices = len(approx)
        
        if num_vertices == 4 :

    
            cv2.polylines(img_rec, [hull], True, (0, 255, 0), 2)
            for point in hull:
                cv2.circle(img_rec, tuple(point[0]), 5, (0, 0, 255), 2)

            # --- 计算中心点 ---
            # 方法 1：对角线的交点（适用于矩形）
            if len(hull) == 4:  # 确保是四边形
                # 提取四个角点
                pts = hull.reshape(-1, 2)  # 转换为 (4, 2) 数组
                # 计算对角线的交点（中点）
                center_x = int((pts[0][0] + pts[2][0]) / 2)
                center_y = int((pts[0][1] + pts[2][1]) / 2)
                center = (center_x, center_y)
            else:
                # 方法 2：所有点的平均值（适用于任意凸包）
                pts = hull.reshape(-1, 2)
                center_x = int(np.mean(pts[:, 0]))
                center_y = int(np.mean(pts[:, 1]))
                center = (center_x, center_y)

            # 打印中心点坐标
            print(f"矩形中心点坐标: {center}")

            # 绘制中心点
            cv2.circle(img_rec, center, 8, (255, 0, 255), -1)  # 紫色圆点
















    img_show = image.cv2image(img_rec, False, False)
    stable_img = image.Image(img_show.width(), img_show.height(), image.Format.FMT_RGB888)
    stable_img.draw_image(0, 0,img_show)

    
    return stable_img


    # # 3. 检测红色和绿色区域
    # hsv = cv2.cvtColor(img_rec, cv2.COLOR_RGB2HSV)
    
# color_threshold_blue1=   [[23,63, 32, 72, -110, -70]]
# color_thresholds_red=   [[10,200, 10, 80, 10, 80]]


    
    # 蓝紫色检测

           
    # # 红色检测（HSV范围）
    # lower_red1 = np.array([0, 43, 46])
    # upper_red1 = np.array([10, 255, 255]) # 
    
    # lower_red2 = np.array([150, 43, 46])
    # upper_red2 = np.array([180, 255, 255])# 红光   
    
    # # 红色
    # mask_red1 = cv2.inRange(hsv, lower_red1, upper_red1)
    # mask_red2 = cv2.inRange(hsv, lower_red2, upper_red2)
    # mask_red = cv2.bitwise_or(mask_red1, mask_red2)  
    

    
    
    
    
    # lower_blue_red = np.array([125, 100, 100])  
    # upper_blue_red = np.array([160, 255, 255])
    # mask_blue_red = cv2.inRange(hsv, lower_blue_red, upper_blue_red) 
    
    # mask_red = cv2.bitwise_or(mask_red2, mask_blue_red) 
    # mask_blue = cv2.bitwise_or(mask_blue1, mask_blue_red)
    # # mask_blue = cv2.bitwise_or(mask_blue1, mask_blue2)
    
    
    # # 形态学去噪


    

    # 4. 计算红/绿中心点
    # def get_center(mask):
    #     contours, _ = cv2.findContours(mask, cv2.RETR_EXTERNAL, cv2.CHAIN_APPROX_SIMPLE)
    #     if contours:
    #         largest = max(contours, key=cv2.contourArea)
    #         M = cv2.moments(largest)
    #         if M["m00"] > 0:
    #             return (int(M["m10"] / M["m00"]), int(M["m01"] / M["m00"]))
    #     return None

    # red_center = get_center(mask_red)
    # blue_center = get_center(mask_blue)

    # 5. 绘制结果
    # 绘制凸包（绿色边框）和顶点（红色圆点）


def Emm_V50_Pos_Control(Usart,dir, vel, dushu):
    cmd = bytearray(16)

    cmd[0] = 0x01  # 地址
    cmd[1] = 0xFD  # 功能码

    cmd[2] = dir   # 方向

    cmd[3] = (vel >> 8) & 0xFF
    cmd[4] = (vel >> 0) & 0xFF

    cmd[5] = 0x00  # 加速度

    cmd[6] = (dushu >> 24) & 0xFF
    cmd[7] = (dushu >> 16) & 0xFF
    cmd[8] = (dushu >> 8) & 0xFF
    cmd[9] = (dushu >> 0) & 0xFF

    cmd[10] = 0x01
    cmd[11] = 0x00
    cmd[12] = 0x6B

    Usart.serial.write_str(cmd[:13])


def Emm_V50_stop(Usart):
    cmd = bytearray([0x01, 0xFE, 0x98, 0x00, 0x6B])
    Usart.serial.write_str(cmd)


def Emm_V5_Origin_Set_O(Usart):
    cmd = bytearray([0x01, 0x93, 0x88, 0x00, 0x6B])
    Usart.serial.write_str(cmd)


def Emm_V5_Origin_Trigger_Return(Usart):
    cmd = bytearray([0x01, 0x9A, 0x00, 0x00, 0x6B])
    Usart.serial.write_str(cmd)






def Usart1_send(x1,y1,mode):
    

    x1_high = (x1 >> 8) & 0xFF  # 高8位
    x1_low = x1 & 0xFF          # 低8位
    y1_high = (y1 >> 8) & 0xFF
    y1_low = y1 & 0xFF
    
    # x2_high = (x2 >> 8) & 0xFF  # 高8位
    # x2_low = x2 & 0xFF          # 低8位
    # y2_high = (y2 >> 8) & 0xFF
    # y2_low = y2 & 0xFF
    
    if mode==1:

        data1 = bytearray([0x01,0xFD,int(x1_high),int(x1_low),int(y1_high),int(y1_low),0x6B])
        # data1 = bytearray([0x01,0xFD,int(x1/2),int(y1/2),0x6B])
        print(f"矩形中心点坐标: {x1,y1}")
        Usart1.serial.write_str(data1)
        
        
    # elif mode==2:
    #     data1 = bytearray([0x2B,0xDD,int(x1_high),int(x1_low),int(y1_high),int(y1_low),int(x2_high),int(x2_low),int(y2_high),int(y2_low),0x25])
        
        
    #     Usart1.serial.write_str(data1)   
        
    
    
    # # 识别黑线  
    # if mode ==1:   
    #     x_scaled = int((x / CAM_WIDTH) * 255)
    #     y_scaled = int((y / CAM_HEIGHT) * 255)
    #     data = bytearray([0x2B, 0x2C, x_scaled, y_scaled, 0x25])
    #     Usart1.serial.write_str(data)  
        
    # # 识别猫狗 发usart    
    # if mode ==2:
    #     x_scaled = int((x / CAM_WIDTH) * 255)
    #     y_scaled = int((y / CAM_HEIGHT) * 255)
    #     data = bytearray([0x3A, 0x4D, x_scaled, y_scaled, 0x5D])
    #     Usart1.serial.write_str(data)        






thresholds = [[35, 55, 60, 80, 43, 63]] 

def find_rec(img):
    
    
    
    # img = cam.read()
    # img.lens_corr(strength=1.7)
    

    # img_rec = image.image2cv(img, False, False).copy()
    # gray_rec = cv2.cvtColor(img_rec, cv2.COLOR_RGB2GRAY)
    
    # # 边缘检测
    # edges = cv2.Canny(gray_rec, 150, 250)
    # kernel = np.ones((4, 4), np.uint8)
    # dilated = cv2.dilate(edges, kernel, iterations=1)

    # # 轮廓检测
    # contours, _ = cv2.findContours(dilated, cv2.RETR_EXTERNAL, cv2.CHAIN_APPROX_SIMPLE)
    
    
    img_rec = image.image2cv(img, False, False).copy()

    
    gray_rec = cv2.cvtColor(img_rec, cv2.COLOR_RGB2GRAY)

    blur = cv2.GaussianBlur(gray_rec, (5, 5), 0)           # 高斯模糊
    _, binary = cv2.threshold(blur, 0, 255, cv2.THRESH_BINARY | cv2.THRESH_OTSU)  # 二值化
    invert = cv2.bitwise_not(binary)                   # 反色

    # 2. 轮廓检测与凸包计算
    contours, _ = cv2.findContours(invert, cv2.RETR_EXTERNAL, cv2.CHAIN_APPROX_SIMPLE)

    
    # 找到最大轮廓
    largest_contour = max(contours, key=cv2.contourArea)
    
    # 多边形逼近和凸包
    epsilon = 0.03 * cv2.arcLength(largest_contour, True)
    poly = cv2.approxPolyDP(largest_contour, epsilon, True)
    hull = cv2.convexHull(poly)  # 计算凸包

    if len(contours) > 0:
        # 筛选出最大的轮廓
        largest_contour = max(contours, key=cv2.contourArea)
        
        epsilon = 0.02 * cv2.arcLength(largest_contour, True)
        approx = cv2.approxPolyDP(largest_contour, epsilon, True)
            
            # filtered_approx = remove_duplicate_points(approx)
        num_vertices = len(approx)
        
        if num_vertices == 4 :
            corners = approx.reshape((4, 2))

            # 绘制顶点和轮廓
            # for corner in corners:
            #     cv2.circle(img_cv, tuple(corner), 4, (0, 255, 0), -1)

            # 绘制四边路径性
            # cv2.drawContours(img_cv, [approx], -1, (0, 255, 0), 1)

            # 洪泛填充外部，如果棋盘外部的背景和棋盘内部的背景不同才需要这一步
            img.flood_fill(corners[0][0] - 5, corners[0][1] - 5, 0.3, 0.3, image.COLOR_BLUE)

            # # 上面出来的结果已经是 点从左上逆时针，所以跳过找顶点
            # tl = corners[0]
            # bl = corners[1]
            # br = corners[2]
            # tr = corners[3]


            # num_points = 10

            # # 生成从角点1到角点2的路径点
            # left_path = np.linspace(tl, bl, num_points, dtype=int)  # 左边
            # right_path = np.linspace(tr, br, num_points, dtype=int)  # 右边
            # top_path = np.linspace(tl, tr, num_points, dtype=int)  # 顶部
            # bottom_path = np.linspace(bl, br, num_points, dtype=int)  # 底部

            # # 绘制路径点
            # for pt in np.vstack([left_path, right_path, top_path, bottom_path]):
            #     x, y = pt
            #     cv2.circle(img_rec, (x, y), 3, (0, 255, 255), -1)  # 画黄点  
                
                
            # usart可以一直发角点坐标+红点，但是单片机在接受之后，只进行一次接收角点，一直收红点
            
            # 坐标错了可能是因为发送太快，或者是多个data包，发多了就容易错，因为帧头帧尾都有可能对上
            
            # 或者直接略去单片机，只用maixcam做题，但是如果涉及到蓝牙联动，也不麻烦其实，但是还得调试，不如直接用单片机
            #后面把菜单加上，还有找红点的优化
                                                      
            if num_vertices == 3:
                shape = "Triangle"
            elif num_vertices == 4:
                shape = "Rectangle"
            elif num_vertices == 5:
                shape = "Pentagon"
            else:
                shape = "Other"

            print(shape)

            cv2.drawContours(img_rec, [approx], -1, (0, 255, 0), 2)


            for corner in corners:
                cv2.circle(img_rec, tuple(corner), 4, (0, 255, 0), -1)

            # 文字标注形状
            # if len(approx) > 0:
            #     x, y = approx[0]
            #     cv2.putText(img_cv, shape, (x, y - 10), cv2.FONT_HERSHEY_SIMPLEX, 0.5, (255, 0, 0), 2)
    img_show = image.cv2image(img_rec, False, False)
    
    # blobs = img.find_blobs(thresholds, pixels_threshold=500)
    # for blob in blobs:
    #     img_show.draw_rect(blob[0], blob[1], blob[2], blob[3], image.COLOR_GREEN)
    stable_img = image.Image(img_show.width(), img_show.height(), image.Format.FMT_RGB888)
    stable_img.draw_image(0, 0,img_show)


    return stable_img
    # disp.show(img_show)
    
# ui1=UI()
thresholds_red=   [[0,80, 0, 80, 10, 80]]
thresholds_white=  [[63, 100, -12, 10, -14, 10]]  

#x y w h 
roi = [0, 0, 320, 320]
area_threshold = 2000
pixels_threshold = 1000
# thresholds = [[ui1.Lmin, ui1.Lmax, ui1.Amin, ui1.Amax, ui1.Bmin, ui1.Bmax]]
invert = False
x_stride = 2
y_stride = 1
merge = True
margin = 10
x_hist_bins_max = 0
y_hist_bins_max = 1


roi_rec1=[40, 40, 40, 40]



#阈值
# l21 100 a55 100 b5 50
color_thresholds_red=   [[90,110, 0, 10, 0, 10]]
# color_threshold_red2=   [[0,80, 0, 80, 10, 80]]
# color_threshold_red3=   [[0,80, 0, 80, 10, 80]]

# color_threshold_blue1=   [[23,63, 32, 72, -110, -70]]
# color_threshold_blue2=   [[0,80, 0, 80, 10, 80]]
# color_threshold_blue3=   [[0,80, 0, 80, 10, 80]]

color_thresholds_total = []

color_thresholds_total.append(thresholds_white)

color_thresholds_total.append(color_thresholds_red)
# color_thresholds_total.append(threshold_black2)
# color_thresholds_total.append(threshold_black3)
# color_thresholds_total.append(color_threshold_blue1)
# color_thresholds_total.append(threshold_white2)
# color_thresholds_total.append(threshold_white3)

Color_num=1

def find_red(img):
    # img = cam.read()
    # img.lens_corr(strength=1.7)
    # img.binary(thresholds_red, zero = False,invert=False)
    global color_thresholds_total
    
    
    img_red=img.copy()
    
    blobs_red = img_red.copy().binary(color_thresholds_red, zero = False,invert=False).find_blobs(thresholds_white, invert, roi, x_stride, y_stride,50,10,merge, margin, x_hist_bins_max, y_hist_bins_max)
    
    if blobs_red :
        if len(blobs_red) > 0:
          
            # time_red=time_red+1 
            # print("findred")
            for b in blobs_red :
                rect_red = b.rect()
                img.draw_rect(rect_red[0], rect_red[1], rect_red[2], rect_red[3], image.COLOR_YELLOW)
                # if time_red>4:
                    # print("red:x:{},y:{}".format(int((rect_red[0]+rect_red[2])/2), int((rect_red[1]+rect_red[3])/2)))     
                    # data2 = bytearray([0x2B,0x2C,int((rect_red[0]+rect_red[2])/2),int((rect_red[1]+rect_red[3])/2),0x25])
                    # Usart1.serial.write_str(data2)
                    # time_red=0
    


    
    # blobs_green = img_red.copy().binary(color_threshold_blue1, zero = False,invert=False).find_blobs(thresholds_white, invert, roi, x_stride, y_stride,50,10,merge, margin, x_hist_bins_max, y_hist_bins_max)
    
    # if blobs_green :
    #     if len(blobs_green) > 0:
          
    #         # time_red=time_red+1 
    #         # print("findred")
    #         for b in blobs_green :
    #             blobs_green = b.rect()
    #             img.draw_rect(blobs_green[0], blobs_green[1], blobs_green[2], blobs_green[3], image.COLOR_GREEN)

    
    img.draw_rect(0, 0, 320, 320, image.COLOR_RED)
   
    
    stable_img = image.Image(img.width(), img.height(), image.Format.FMT_RGB888)
    stable_img.draw_image(0, 0,img)


    return stable_img    
    
def find_Line(img):
    
##找线只需要把色块的水平值找出来就行，然后pid对线

##停车用色块灰度如何呢

    img_line=img.copy()
    img_grey_rec=img.copy()
    
    blobs_red = img_line.binary(thresholds_red, zero = False,invert=False).find_blobs(thresholds_white, invert, roi, x_stride, y_stride,50,10,merge, margin, x_hist_bins_max, y_hist_bins_max)
    
    blobs_rec1 = img_grey_rec.binary(thresholds_red, zero = False,invert=False).find_blobs(thresholds_white, invert, roi_rec1, x_stride, y_stride,50,10,merge, margin, x_hist_bins_max, y_hist_bins_max)
    
    
    
    if blobs_red :
        if len(blobs_red) > 0:
          
            # time_red=time_red+1 
            # print("findred")
            for b in blobs_red :
                rect_red = b.rect()
                img.draw_rect(rect_red[0], rect_red[1], rect_red[2], rect_red[3], image.COLOR_RED)
                # if time_red>4:
                    # print("red:x:{},y:{}".format(int((rect_red[0]+rect_red[2])/2), int((rect_red[1]+rect_red[3])/2)))     
                    # data2 = bytearray([0x2B,0x2C,int((rect_red[0]+rect_red[2])/2),int((rect_red[1]+rect_red[3])/2),0x25])
                    # Usart1.serial.write_str(data2)
                    # time_red=0
    
    if blobs_rec1 :
        if len(blobs_rec1) > 0:
          
            # time_red=time_red+1 
            # print("findred")
            for b in blobs_rec1 :
                rect_rec1 = b.rect()
                img.draw_rect(rect_rec1[0], rect_rec1[1], rect_rec1[2], rect_rec1[3], image.COLOR_RED)
                print("find success")
                # if time_red>4:
                    # print("red:x:{},y:{}".format(int((rect_red[0]+rect_red[2])/2), int((rect_red[1]+rect_red[3])/2)))     
                    # data2 = bytearray([0x2B,0x2C,int((rect_red[0]+rect_red[2])/2),int((rect_red[1]+rect_red[3])/2),0x25])
                    # Usart1.serial.write_str(data2)
                    # time_red=0
                    
    img.draw_rect(0, 0, 320, 320, image.COLOR_RED)
    
    img.draw_rect(40, 40, 40, 40, image.COLOR_YELLOW)
    
    stable_img = image.Image(img.width(), img.height(), image.Format.FMT_RGB888)
    stable_img.draw_image(0, 0,img)


    return stable_img    

def image_detect(img):
    t = time.time_ms()
    
    img_detect=img.copy()

    
    objs = detector.detect(img_detect, conf_th = 0.5, iou_th = 0.45)
    
    for obj in objs:
        img.draw_rect(obj.x, obj.y, obj.w, obj.h, color = image.COLOR_RED)
        msg = f'{detector.labels[obj.class_id]}: {obj.score:.2f}'
        img.draw_string(obj.x, obj.y, msg, color = image.COLOR_RED)
        
        # data = bytearray([0xF3,0xF4,int((obj.x+obj.w)/2),int((obj.y+obj.h)/2),obj.class_id,0xF5])
        
        # Usart1.serial.write_str(data)

        # print("x:{},y:{}, data: {}".format(int((obj.x+obj.w)/2), int((obj.y+obj.h)/2), obj.class_id))
        
        if obj.class_id ==0x0F:
            print("find cat success")
   


        elif obj.class_id ==0x00:
            print("find dog success")



           

                    
 
    stable_img = image.Image(img.width(), img.height(), image.Format.FMT_RGB888)
    stable_img.draw_image(0, 0,img)
    
    return stable_img 



#拍照
interval_time=0

def image_save(img):
    
    interval_time+1
    
    if interval_time>=30 :

        timestamp = datetime.datetime.fromtimestamp(time.time()).strftime('%Y-%m-%d_%H-%M-%S')
        file_name = f"photo_{timestamp}.jpg"
        save_path = os.path.join("/root/cat_photo", file_name)
        img.save(save_path)
        
        interval_time=0
   

    stable_img = image.Image(img.width(), img.height(), image.Format.FMT_RGB888)
    stable_img.draw_image(0, 0,img)
    
    return stable_img 


           

                    
    # fps="fps: "+str(int(1000 / (time.time_ms() - t)))
    # img.draw_string(0,200,fps,color = image.COLOR_RED, scale=2)
    # disp.show(img)     





def draw_buttons(img, buttons):
    for label, btn in buttons.items():
        size = image.string_size(label)
        btn["size"] = [8 * 2 + size.width(), 12 * 2 + size.height()]
        btn["rect"] = btn["pos"] + btn["size"]
        x, y = btn["pos"]
        img.draw_string(x + 8, y + 12, label, btn["color"])
        # img.draw_rect(*btn["rect"], image.COLOR_WHITE, 2)


#第一页
start_press = False
color_press = False
Num_press =False
Line_press=False
Detect_press=False
Take_photo_press=False

#第二页
choice_press = False


#二级菜单 颜色采集

acquire_press =False
Turn_press = False
Save_press= False


#菜单键
Ex_fun_press=False
Pageadd_press =False
Pagemin_press =False
Exit_press =False

Setting_press = False

pressed_already = False
last_x = 0
last_y = 0
last_pressed = False

page_num=1
fun_num=0 

##添加新按键 需要在这定义并且global 且需要在下面小else 中书写触发按键, 触发内容写在大else里，同时退出键记得写Flase

def ui_design(backimg,img):
   
    #功能键
    global start_press,color_press,Num_press,Line_press,Detect_press,Take_photo_press
    
    #第二页
    global choice_press
    #菜单键
    global Ex_fun_press,Pageadd_press,Pagemin_press,Exit_press
    
    #采集
    global acquire_press
    global Turn_press
    global Save_press
    global pressed_already ,last_x ,last_y,last_pressed
    global page_num
    global fun_num
    
    global color_thresholds_red
    global threshold_red2
    global threshold_red3

    global color_threshold_blue1
    global threshold_blue2
    global threshold_blue3
    global Color_num 
    
#菜单绘制

   ##找色 屏幕调参页
    if color_press and fun_num==1 :
        buttons_color = {
        "Acquir":  {"pos": [0, 150],  "color": image.COLOR_GREEN},
        "Save":  {"pos": [0, 195],  "color": image.COLOR_GREEN},
        "Turn":  {"pos": [0, 240], "color": image.COLOR_GREEN},
    }

        # 计算按钮尺寸
        for label, btn in buttons_color.items():
            size = image.string_size(label)
            btn["size"] = [8 * 2 + size.width(), 12 * 2 + size.height()]
            btn["rect"] = btn["pos"] + btn["size"]
            
        #绘制标签    
        for label, btn in buttons_color.items():
                x, y = btn["pos"]
                backimg.draw_string(x + 8, y + 12, label, btn["color"])
                # backimg.draw_rect(*btn["rect"], image.COLOR_WHITE, 2)  
                
    if start_press and fun_num==1 :
        buttons_color = {
        "Add":  {"pos": [0, 150],  "color": image.COLOR_GREEN},#++
        "C":  {"pos": [0, 195],  "color": image.COLOR_GREEN}, #HSV 三相改变
        "Sub":  {"pos": [0, 240], "color": image.COLOR_GREEN}, # --
    }

        # 计算按钮尺寸
        for label, btn in buttons_color.items():
            size = image.string_size(label)
            btn["size"] = [8 * 2 + size.width(), 12 * 2 + size.height()]
            btn["rect"] = btn["pos"] + btn["size"]
            
        #绘制标签    
        for label, btn in buttons_color.items():
                x, y = btn["pos"]
                backimg.draw_string(x + 8, y + 12, label, btn["color"])
                # backimg.draw_rect(*btn["rect"], image.COLOR_WHITE, 2)    
                             
                  
    #第一页
    elif page_num ==1 and fun_num==0:  
        
        
        buttons_page1 = {
            
            "Start":  {"pos": [0, 0],  "color": image.COLOR_GREEN},
            "F_Color":  {"pos": [0, 60], "color": image.COLOR_GREEN},
            "Fd_Num":  {"pos": [0, 120], "color": image.COLOR_GREEN},
            "Fd_Line":  {"pos": [0, 180], "color": image.COLOR_GREEN},
            "Fd_Cat":  {"pos": [0, 240], "color": image.COLOR_GREEN},
            "Tk_Photo":  {"pos": [0, 300], "color": image.COLOR_GREEN},            
        }

        # 计算按钮尺寸
        for label, btn in buttons_page1.items():
            size = image.string_size(label)
            btn["size"] = [8 * 2 + size.width(), 12 * 2 + size.height()]
            btn["rect"] = btn["pos"] + btn["size"]
            
        #绘制标签    
        for label, btn in buttons_page1.items():
                x, y = btn["pos"]
                backimg.draw_string(x + 8, y + 12, label, btn["color"])
                backimg.draw_rect(*btn["rect"], image.COLOR_WHITE, 2)  
            
    elif page_num ==2 and fun_num==0:  
        
        
        buttons_page2 = {
            "CHoice":  {"pos": [0, 0],  "color": image.COLOR_GREEN},
            # "Fd_Num":  {"pos": [0, 60], "color": image.COLOR_GREEN},
        }
        
        for label, btn in buttons_page2.items():
            size = image.string_size(label)
            btn["size"] = [8 * 2 + size.width(), 12 * 2 + size.height()]
            btn["rect"] = btn["pos"] + btn["size"]
            
        #绘制标签    
        for label, btn in buttons_page2.items():
                x, y = btn["pos"]
                backimg.draw_string(x + 8, y + 12, label, btn["color"])
                # backimg.draw_rect(*btn["rect"], image.COLOR_WHITE, 2)     
            



                
    # 一个键点一下去采集值
    # 采完按退出键
    # 再按一个colour键换颜色，就可以采集了            
                           
    #功能键,常驻
    
    # 定义按钮数据
    buttons_fun = {
        #功能键
        "EX_Fun":   {"pos": [400, 120], "color": image.COLOR_BLUE},
        "Page+":   {"pos": [400, 180], "color": image.COLOR_ORANGE},
        "Page-":   {"pos": [400, 240], "color": image.COLOR_ORANGE},
        "EXIT":   {"pos": [400, 300], "color": image.COLOR_RED}
    }

  
    for label, btn in buttons_fun.items():
        size = image.string_size(label)
        btn["size"] = [8 * 2 + size.width(), 12 * 2 + size.height()]
        btn["rect"] = btn["pos"] + btn["size"]
        
      
    for label, btn in buttons_fun.items():
            x, y = btn["pos"]
            backimg.draw_string(x + 8, y + 12, label, btn["color"])
            # backimg.draw_rect(*btn["rect"], image.COLOR_WHITE, 2)    
     
     
     
     
     
     
     
     
     
     
     
     
     
            
    x, y, pressed = ts.read()
      
     
    if pressed:
        if x<80 or x>400:
            x, y = image.resize_map_pos_reverse(backimg.width(), backimg.height(), disp.width(), disp.height(), image.Fit.FIT_CONTAIN, x, y)
            
            if x != last_x or y != last_y or pressed != last_pressed:
                # print(x, y, pressed)
                last_x = x
                last_y = y
                last_pressed = pressed 
                
            backimg.draw_circle(x, y, 1, image.Color.from_rgb(255, 255, 255), 2)
        else:
            x, y = image.resize_map_pos_reverse(img.width(), img.height(), disp.width(), disp.height(), image.Fit.FIT_CONTAIN, x, y)
            if x != last_x or y != last_y or pressed != last_pressed:
                # print(x, y, pressed)
                last_x = x
                last_y = y
                last_pressed = pressed 
            img.draw_circle(x, y, 1, image.Color.from_rgb(255, 255, 255), 2)
            # x, y = image.resize_map_pos_reverse(backimg.width(), backimg.height(), disp.width(), disp.height(), image.Fit.FIT_CONTAIN, x, y)
        
        # 按钮状态
        pressed_btn = None
        





        #功能键第一页
        if page_num==1 and fun_num==0:
            for label, btn in buttons_page1.items():
                
                # print(label)
                
                
                if is_in_button(x, y, btn["rect"]):
                    pressed_btn = label
                    break  

            if pressed_btn == "Start":
                start_press=True
                fun_num=1
            elif pressed_btn == "F_Color":
                color_press=True
                fun_num=1
            elif pressed_btn == "Fd_Num":
                Num_press=True
                # fun_num=1
            elif pressed_btn == "Fd_Line":
                Line_press=True
                # fun_num=1
            elif pressed_btn == "Fd_Cat":
                Detect_press=True
                # fun_num=1
            elif pressed_btn == "Tk_Photo":
                Take_photo_press=True
                # fun_num=1
            
            
        #功能键第二页
        elif page_num==2 and fun_num==0:
            for label, btn in buttons_page2.items():
                try:
                    if is_in_button(x, y, btn["rect"]):
                        pressed_btn = label
                        break
                    if not isinstance(btn, dict): 
                        continue  
                except AttributeError:  
                    print(f"跳过无效按钮: {label}")
                    continue

            if pressed_btn == "CHoice":
                choice_press=True
            # elif pressed_btn == "Page-":
            #     Pagemin_press=True
            # elif pressed_btn == "EXIT":
            #     Exit_press=True
            
        elif color_press and fun_num==1:                       
                #采集
                
            for label, btn in buttons_color.items():
                if is_in_button(x, y, btn["rect"]):
                    pressed_btn = label
                    break

            if pressed_btn == "Acquir":
                
                acquire_press=True
                fun_num=2
                
            elif pressed_btn == "Turn":
                
                Turn_press=True            
                # fun_num=2
            elif pressed_btn == "Save":
                
                Save_press=True            
                           
                

        
        #菜单键
        for label, btn in buttons_fun.items():
            if is_in_button(x, y, btn["rect"]):
                pressed_btn = label
                break  # 只处理第一个匹配的按钮

        if pressed_btn == "EX_Fun":
            Ex_fun_press=True
        elif pressed_btn == "Page+":
            Pageadd_press=True
        elif pressed_btn == "Page-":
            Pagemin_press=True
        elif pressed_btn == "EXIT":
            Exit_press=True

 
    # global start_press,color_press,Num_press,Line_press
    
    # #第二页
    # global choice_press


## 目前是 采集页面有点bug，点退出可能会直接出两次，而且Turn键会一直执行，可能逻辑还需要再改改
          
    else:
        

        #菜单键
        # print(start_press,color_press,Num_press,Line_press)
        # print(page_num,fun_num,acquire_press,Color_num) 
     
        if Ex_fun_press:
            Ex_fun_press=False
            start_press, color_press, Num_press, Line_press,Detect_press,Take_photo_press=  False, False,False, False, False, False
            
            acquire_press ,Turn_press = False ,False

            if fun_num==1:
                fun_num=0
            elif fun_num==2:
                fun_num=0    
           
                       
        elif Pageadd_press:

            page_num+=1
            if page_num>2: page_num=1
            print(page_num)
            Pageadd_press=False
            

        elif Pagemin_press:
            print(page_num)
            page_num-=1
            if page_num<1: page_num=2
            Pagemin_press=False
            
        elif Exit_press:
            
            infoimg = image.Image(disp.width(), disp.height(), image.Format.FMT_RGB888)
            infoimg.draw_string(
                disp.width() // 2 - 80, disp.height() // 2, "EXITING...", 
                color=iRGB(255, 0, 0), scale=2
            )
            disp.show(infoimg)
            
            Exit_press=False
            
            return False,None
                
        
        #第一页功能键
        
        ##找矩形
        elif start_press:

            # processed_img = find_rec(img.copy()) 
            
            processed_img = opencv_ops(img.copy())
            
            if Ex_fun_press:
                start_press = False


            if processed_img:
                
                if processed_img.format() == image.Format.FMT_RGB888:
                    # print("format success")
                    return True, processed_img.copy()
                    
            print("fail")
            return True, img.copy()
        
        ##找色
        elif color_press:
            
            processed_img = find_red(img.copy())
            # processed_img = opencv_ops(img.copy())


            
            
            # point_to_point(5000,5000)
            
            # print("turn left ")            
            # Emm_V50_Pos_Control(Usart1,0, 20, 1000)
            # print("turn left ")
                
            if acquire_press :
                
                threshold = collect_threshold_LAB(img,x,y)
                # print(x,y)
                
                usr_thresholds = list(threshold)
                # print(usr_thresholds) 
                
                if Color_num==1:
                    color_thresholds_red = [usr_thresholds]
                
                 
            #     elif Color_num==2:
            #         color_threshold_blue1 = [usr_thresholds]


            

                
                if Ex_fun_press:
                    acquire_press=False
                    fun_num=1 
                            
            elif Turn_press :
                
                Color_num+=1
                
                if Color_num > 2 :
                    Color_num=1 
                            
                if Ex_fun_press:
                    Ex_fun_press=False  
                    fun_num=1    
            
                Turn_press=False
                color_press=True
            # elif Save_press :    
            #     # color_thresholds_total = []
            #     # color_thresholds_total.append(threshold_red)
            #     # color_thresholds_total.append(threshold_black1)
            #     # color_thresholds_total.append(threshold_black2)
            #     # color_thresholds_total.append(threshold_black3)
                
            #     # color_thresholds_total.append(threshold_white1)
            #     # color_thresholds_total.append(threshold_white2)
            #     # color_thresholds_total.append(threshold_white3)
            #     Save_press=False 
                
                
            # processed_img.draw_string(80, 60, str(Color_num), image.COLOR_PURPLE)                
            processed_img.draw_string(80, 120, str(color_thresholds_red), image.COLOR_PURPLE)               

                            
            if processed_img:
               
                if processed_img.format() == image.Format.FMT_RGB888:
                    # print("format success")
                    return True, processed_img.copy()

            return True, img.copy()
        
        
    ##找线
        elif Line_press:
            
           
            
            processed_img = opencv_ops(img.copy()) 
            
            point_to_point(-5000,-5000)
            
            print("turn right ")
            Line_press=False   
                   
            # if Ex_fun_press:
            #     Line_press=False
            
                
            if processed_img:
                # 显示前验证
                if processed_img.format() == image.Format.FMT_RGB888:
                    # print("format success")
                    return True, processed_img.copy()
                    
            # 失败时返回原始图像
            print("fail")
            return True, img.copy()            


        elif Detect_press:
            
           
            
            processed_img = opencv_ops(img.copy()) 
            
                        
            if Ex_fun_press:
                Detect_press=False
            
                
            if processed_img:
                if processed_img.format() == image.Format.FMT_RGB888:
                    return True, processed_img.copy()

            print("fail")
            return True, img.copy() 

                    
        elif Take_photo_press:
            
           
            
            processed_img = opencv_ops(img.copy())
            
                        
            if Ex_fun_press:
                Take_photo_press=False
            
                
            if processed_img:
                
                if processed_img.format() == image.Format.FMT_RGB888:
                    # print("format success")
                    return True, processed_img.copy()
                    
            print("fail")
            return True, img.copy()                  




    
            
    # time.sleep_ms(1)
    return True, img            
            
                    

     
   
def ui_dis():
    current_time = time.time()
       
    background=image.Image(480, 320, image.Format.FMT_RGB888)
    
    img = cam.read()
    
   
    

    
    exit_flag,processed_img = ui_design(background,img)
    
    # print("Finish")
    
    # 计算缩放后的尺寸（从240×240到320×320）
    # 使用双线性插值缩放图像
    # scaled_img = processed_img.resize(320, 320)
    
    # # 绘制缩放后的图像到原来的位置(80,0)
    # background.draw_image(80, 0, scaled_img)
    
    
    

    background.draw_image(80, 0, processed_img)
    disp.show(background) 
    
    last_time=time.time()
    time_used = last_time - current_time
    print(time_used)
    current_time, last_time=0, 0   
    # return True
    return exit_flag
def main():
    
    while not app.need_exit():
        
       
        # find_qipan()
        # find_qizi()
        # menu()
        # find_red()
        
        opencv_ops_dir()
        
        # if not ui_dis():
        #     break
        
if __name__ == '__main__':
    try:
        main()
   
    except Exception:
        import traceback
        e = traceback.format_exc()
        print(e)
        # img = image.Image(disp.width(), disp.height())
        # img.draw_string(2, 2, e, image.COLOR_WHITE, font="hershey_complex_small", scale=0.6)
        # disp.show(img)
        while not app.need_exit():
            time.sleep(0.2)
