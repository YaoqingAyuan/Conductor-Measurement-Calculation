//点转化模块头文件，储存表示度分秒角度的结构体及其相关的转化函数
#ifndef Angle_conversion_module
#define Angle_conversion_module
#pragma once

const double PI = 3.14159265358979323846;//全局变量Π，角度转化的钥匙

//结构体dee_min_sec_angle,度分秒角度，由三个（双精度浮点）变量构成
//用于表示度分秒角度
struct DMS_angle {
	int degree;
	int minute;
	double second;};

//度分秒角度-小数转化函数
double angleDMS_to_angle_dot(DMS_angle input_angle) {
	double angle_dot = input_angle.degree + (input_angle.minute / 60.0) + (input_angle.second / 3600.0);
	return angle_dot;};  

//小数-度分秒转化函数
DMS_angle angle_dot_to_angleDMS(double input_angle_dot) {
	DMS_angle dms_angle; //用于返回度分秒角度的局部变量
	// 计算度数
	dms_angle.degree = static_cast<int>(input_angle_dot); //static_cast<int>为变量转化模块，这里直接砍去小数部分保留整数
	// 计算分钟（将角度的小数部分转换为分钟）
	double fractionalPart = input_angle_dot - dms_angle.degree;
	dms_angle.minute = static_cast<int>(fractionalPart * 60);
	// 计算秒数（将分钟的小数部分转换为秒）
	fractionalPart = (fractionalPart * 60 - dms_angle.minute) * 60;
	dms_angle.second = fractionalPart;
	return dms_angle;};

//小数角度-弧度转化函数
double angle_dot_to_radian(double input_angle) {
	double angle_radian = input_angle * PI / 180;
	return angle_radian;}

//弧度-小数角度转化函数
double radian_to_angle_dot(double input_radian) {
	double angle_dot = input_radian * 180 / PI;
	return angle_dot;};


//函数:计算度分秒的角度加减运算的函数（写成两个函数算了！！！）
static double Plus_DMSangle(DMS_angle point1, DMS_angle point2) {
	//2参数：两个dee_min_sec_angle结构体作为方位角，计算两角加（+）法
	double point1_dot, point2_dot, angle_dot; //存储小数点角度的double变量
	point1_dot = angleDMS_to_angle_dot(point1);
	point2_dot = angleDMS_to_angle_dot(point2);
	angle_dot = point1_dot + point2_dot;
	return angle_dot;};

static double Reduce_DMSangle(DMS_angle point1, DMS_angle point2) {
	//2参数：两个dee_min_sec_angle结构体作为方位角，计算两角减（-）法
	double point1_dot, point2_dot, angle_dot; //存储小数点角度的double变量
	point1_dot = angleDMS_to_angle_dot(point1);
	point2_dot = angleDMS_to_angle_dot(point2);
	angle_dot = point1_dot - point2_dot;
	return angle_dot;};


#endif // Angle_conversion_module
