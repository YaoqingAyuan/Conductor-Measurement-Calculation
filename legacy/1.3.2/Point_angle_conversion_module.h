//点角转化模块，储存点与角度之间的转化模块
#ifndef Point_angle_conversion_module
#define Point_angle_conversion_module
#pragma once

struct coordinate_points //结构体:坐标点，含两个double变量
{
	double X;
	double Y;};

//函数:输入两个已知点，返回一个方位角()
/*角度与弧度：atan()函数返回的是弧度制角度，而不是度数制*/
	/*如果你有一个以度数表示的角度值，你需要将其转换为弧度制才能使用 atan() 函数
	转换公式是：弧度 = 度数 ×(π / 180)。*/
double twopoint_to_azimuth(coordinate_points one, coordinate_points two)
{
	double delta_x = two.X - one.X; //算出x，y坐标的变化量
	double delta_y = two.Y - one.Y;

	//使用 atan2 函数直接计算出弧度制的角度
	//atan2 函数考虑了四个象限，因此不需要手动判断
	double alpha = atan2(delta_y, delta_x);

	// 确保 alpha 在 [-π, π] 范围内
	if (alpha < 0) {
		alpha += 2 * PI;
	}
	
	//这个alpha为弧度制角，转化为小数角（毕竟也就这里能用到了）
	return radian_to_angle_dot(alpha);
	
}

#endif //Point_angle_conversion_module


//double alpha = atan(delta_y / delta_x);//此时夹角alpha为弧度制角

	//if (delta_x > 0)
	//{
	//	if (delta_y > 0)
	//	{
	//		//第一象限
	//		alpha = alpha;
	//	}
	//	//第四象限
	//	alpha = alpha + 2 * PI;
	//}
	//else
	//{
	//	//第二象限与第三象限
	//	alpha = alpha + PI;
	//}