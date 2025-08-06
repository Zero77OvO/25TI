import cv2
import numpy as np

def image_to_custom_coords(image_path, output_file="shape_coords.c", scale=1.0):
    img = cv2.imread(image_path)
    if img is None:
        print("无法读取图片！请检查路径是否正确。")
        return

    gray = cv2.cvtColor(img, cv2.COLOR_BGR2GRAY)
    _, binary = cv2.threshold(gray, 100, 255, cv2.THRESH_BINARY_INV)

    # 获取轮廓用于计算中心点
    contours, _ = cv2.findContours(binary, cv2.RETR_EXTERNAL, cv2.CHAIN_APPROX_NONE)
    if not contours:
        print(" 无轮廓！")
        return
    contour = max(contours, key=cv2.contourArea)

    # 图像重心，用于角度计算
    M = cv2.moments(contour)
    cx = int(M["m10"] / M["m00"]) if M["m00"] != 0 else 0
    cy = int(M["m01"] / M["m00"]) if M["m00"] != 0 else 0

    # 检测角点
    corners = cv2.goodFeaturesToTrack(gray, maxCorners=200, qualityLevel=0.01, minDistance=10)
    if corners is None:
        print("未检测到角点！")
        return
    corners = corners.astype(np.intp).reshape(-1, 2)

    # 可视化角点和中心点
    debug_img = img.copy()
    for x, y in corners:
        cv2.circle(debug_img, (x, y), 4, (0, 0, 255), 1)
    cv2.circle(debug_img, (cx, cy), 6, (0, 255, 0), -1)
    cv2.imshow("角点 + 中心点", debug_img)
    cv2.waitKey(0)
    cv2.destroyAllWindows()

    # 计算每个角点与中心的夹角，用于排序（顺时针）
    centered_corners = []
    for x, y in corners:
        dx = x - cx
        dy = y - cy
        angle = np.arctan2(dy, dx)  # [-π, π]
        centered_corners.append((angle, x, y))


    # 写入 .c 文件
    with open(output_file, "w") as f:
        f.write("Point custom_points[] = {\n")
        for angle, x, y in centered_corners:
            fx = (x - cx) * scale
            fy = (y - cy) * scale
            f.write("    {%.2f, %.2f},\n" % (fx, fy))
        f.write("};\n")
        f.write(f"int custom_point_count = {len(centered_corners)};\n")

    print(f"✅ 顺时针角点坐标已保存到 {output_file}，共 {len(centered_corners)} 个点")








if __name__ == '__main__':
   
       image_to_custom_coords("C:/Users/SuYan/Desktop/F407_v1.1.0/custom_photo/123.png","C:/Users/SuYan/Desktop/F407_v1.1.0/custom_photo/shape_coords.c")
   
