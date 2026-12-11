//点转化模块头文件，储存表示度分秒角度的结构体及其相关的转化函数
//1.2版本更新：小数角度-度分秒转化函数优化，不会丢掉负号
//1.3版本更新：增加度分秒输出函数，主函数将使用专门的函数
#ifndef Angle_conversion_module
#define Angle_conversion_module
#pragma once

const double PI = 3.14159265358979323846;//全局变量Π，角度转化的钥匙

//结构体dee_min_sec_angle,度分秒角度，由三个（双精度浮点）变量构成
//用于表示度分秒角度
struct DMS_angle {
	int degree;
	int minute;
	double second;
};

//度分秒角度-小数转化函数
double angleDMS_to_angle_dot(DMS_angle input_angle) {
	double angle_dot = input_angle.degree + (input_angle.minute / 60.0) + (input_angle.second / 3600.0);
	return angle_dot;
};

//小数-度分秒转化函数（1.2更新：进入的为负数，不会丢掉负号）
DMS_angle angle_dot_to_angleDMS(double input_angle_dot) {
    DMS_angle dms_angle; //用于返回度分秒角度的局部DMS_angle型结构体变量
    bool is_negative = input_angle_dot < 0; //检查是否为负数
    input_angle_dot = fabs(input_angle_dot); //取绝对值，以便后续计算

    dms_angle.degree = static_cast<int>(input_angle_dot); //计算度数，并转换为整数
    //计算分钟（将角度的小数部分转换为分钟）
    double fractionalPart = (input_angle_dot - dms_angle.degree) * 60;
    dms_angle.minute = static_cast<int>(fractionalPart); //转换为整数
    //计算秒数（将分钟的小数部分转换为秒）
    fractionalPart = (fractionalPart - dms_angle.minute) * 60;
    dms_angle.second = fractionalPart;

    //如果原始角度为负，则调整度分秒结构体的负号
	//逻辑：度分秒以此判断，如果为0，加到后一个上
	if (is_negative) //判断角为负的，否则保留原值
	{
		if (dms_angle.degree != 0) //判断角度是否不等于0
		{
			dms_angle.degree = -dms_angle.degree; //是的话，角度加负号
		}
		else if (dms_angle.minute != 0) //否则，再看看分是否为0
		{
			dms_angle.minute = -dms_angle.minute; //是的话，分加负号
		}
		else if (dms_angle.second != 0) //否则看看秒是否为0
		{
			dms_angle.second = -dms_angle.second; //是的话，秒加负号
		}
	};

    return dms_angle;
};

//小数角度-弧度转化函数
double angle_dot_to_radian(double input_angle) {
	double angle_radian = input_angle * PI / 180;
	return angle_radian;
}

//弧度-小数角度转化函数
double radian_to_angle_dot(double input_radian) {
	double angle_dot = input_radian * 180 / PI;
	return angle_dot;
};


//函数:计算度分秒的角度加减运算的函数（写成两个函数算了！！！）
static double Plus_DMSangle(DMS_angle point1, DMS_angle point2) {
	//2参数：两个dee_min_sec_angle结构体作为方位角，计算两角加（+）法
	double point1_dot, point2_dot, angle_dot; //存储小数点角度的double变量
	point1_dot = angleDMS_to_angle_dot(point1);
	point2_dot = angleDMS_to_angle_dot(point2);
	angle_dot = point1_dot + point2_dot;
	return angle_dot;
};

static double Reduce_DMSangle(DMS_angle point1, DMS_angle point2) {
	//2参数：两个dee_min_sec_angle结构体作为方位角，计算两角减（-）法
	double point1_dot, point2_dot, angle_dot; //存储小数点角度的double变量
	point1_dot = angleDMS_to_angle_dot(point1);
	point2_dot = angleDMS_to_angle_dot(point2);
	angle_dot = point1_dot - point2_dot;
	return angle_dot;
};

static double DMS_angle_Output(DMS_angle input_DMS) {
	//以标准化格式输出度分秒角度：度(-)分(-)秒
	printf("%d(-)%d(-)%.2f\n",input_DMS.degree,input_DMS.minute,input_DMS.second);
	return 0;
}

#endif // Angle_conversion_module
