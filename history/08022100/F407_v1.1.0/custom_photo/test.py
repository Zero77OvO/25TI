import cv2
import numpy as np
import os
import math

def point_distance(p1, p2):
    return math.hypot(p1[0] - p2[0], p1[1] - p2[1])

def simplify_contour_points(points, min_distance=4):
    if not points:
        return []

    simplified = [points[0]]
    for pt in points[1:]:
        if point_distance(pt, simplified[-1]) >= min_distance:
            simplified.append(pt)
    return simplified

def extract_contours(image_path, output_file, scale,canny_thresh1=150, canny_thresh2=250, dilate_kernel_size=4):

    # 读取图像
    img_rec = cv2.imread(image_path)
    if img_rec is None:
        raise FileNotFoundError(f"图像无法读取: {image_path}")

    # 转为灰度图
    gray_rec = cv2.cvtColor(img_rec, cv2.COLOR_RGB2GRAY)

    # Canny 边缘检测
    edges = cv2.Canny(gray_rec, canny_thresh1, canny_thresh2)

    # 膨胀处理
    kernel = np.ones((dilate_kernel_size, dilate_kernel_size), np.uint8)
    dilated = cv2.dilate(edges, kernel, iterations=1)

    # 查找轮廓
    contours, _ = cv2.findContours(dilated, cv2.RETR_EXTERNAL, cv2.CHAIN_APPROX_NONE)

    simplified_contour_points = []

    for contour in contours:
        points = contour.reshape(-1, 2).tolist()
        simplified = simplify_contour_points(points, min_distance=4)
        if len(simplified) >= 3:  # 至少保留3个点才有效
            simplified_contour_points.append(simplified)

    # 写入 .c 文件
    with open(output_file, "w") as f:
        f.write("// 提取轮廓坐标（简化后），格式为整数\n")
        f.write("typedef struct { int x; int y; } Point;\n\n")

        for idx, points in enumerate(simplified_contour_points):
            # f.write(f"const Point contour_{idx+1}[] = {{\n")
            for x, y in points:
                f.write(f"    {{ {int(x)* scale}, {int(y)*scale} }},\n")
            # f.write("};\n\n")

    # 可视化简化后轮廓（可选）
    result_img = img_rec.copy()
    for contour in simplified_contour_points:
        contour_np = np.array(contour, dtype=np.int32).reshape((-1, 1, 2))
        cv2.drawContours(result_img, [contour_np], -1, (0, 255, 0), 2)

    cv2.imshow('Simplified Contours', result_img)
    cv2.waitKey(0)
    cv2.destroyAllWindows()

    return simplified_contour_points

# 使用示例
if __name__ == "__main__":
    image_path = "C:/Users/SuYan/Desktop/F407_v1.1.0/custom_photo/ow3.png"
    output_file = "C:/Users/SuYan/Desktop/F407_v1.1.0/custom_photo/shape_coords.c"
    
    contours = extract_contours(image_path, output_file,8)
    
    print(f"共输出 {len(contours)} 个简化轮廓")
    for i, contour in enumerate(contours):
        print(f"轮廓 {i+1} 简化后保留 {len(contour)} 个点")

