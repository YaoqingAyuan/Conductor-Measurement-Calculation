#include<iostream>
#include <string>
#include <cmath> 
#include <cstdio>
#include <vector>
#include <numeric>
//全局变量Π(圆周率)，放头文件里了
//自己写的头文件，里面是自己整合的函数，减少这边代码的数量
#include"Angle_conversion_module.h" 
#include"Point_angle_conversion_module.h"
using namespace std;

//目标：输入一串度分秒左角观测值，经过一系列步骤，算出坐标
// 1.0版本测试出的问题：
// 1.数据错的离谱，从方位角计算的那一刻起，数据就出现了巨大的偏差
// 2.方位角改正数计算有问题（过于混沌，不会描述，看来还得自己算）
// 3.“输入错误”检查机制现阶段非常鸡肋，1.1版本ban了，等后续版本套壳UI后再考虑
int main()
{
	//变量：左角观测值数量，以此生成对应数量的数组
	int point_number;
	cout << "请输入左角观测值的数量：" << endl;
	cin >> point_number; //手动输入数量（根据示意图）
	cout << "请依次输入几个左角观测值的度分秒结构：" << endl;
	vector<DMS_angle> left_angle_Observation_values(point_number); // 使用vector存储观测值
	vector<double>left_angle_Observation_values_dot(point_number);// 使用vector存储观测值-小数格式表示，用于后续计算

	//数据输入与检查
	
	//for循环输入左角观测值
	for (int i = 0; i < point_number; ++i) {
		cout << "输入第 " << i + 1 << " 个左角观测值（格式为：度 分 秒）：" << endl;
		//分别输入输入第i个元素的左角观测值的度分秒
		cin >> left_angle_Observation_values[i].degree >> left_angle_Observation_values[i].minute >> left_angle_Observation_values[i].second;
		//就地转化为小数表示，存入数组left_angle_Observation_values_dot的第i个元素中
		left_angle_Observation_values_dot[i] = angleDMS_to_angle_dot(left_angle_Observation_values[i]);
	}

	//遍历输出你输入的方位角（人眼检查，不对的话关掉再来一次）
	cout << "输入的左角观测值如下：" << endl;
	for (size_t i = 0; i < point_number; i++)
	{
		cout << left_angle_Observation_values[i].degree << "-"
			 << left_angle_Observation_values[i].minute << "-"
			 << left_angle_Observation_values[i].second << endl;
	}

	//1.0版本到这里就出问题了！方位角都错了，其他的也不说了，1.1版本重构吧

	//录入初始点数据（人眼检查）
	vector<double>coordinate_azimuth_angle(point_number + 1); //使用vector存储观测值
	coordinate_points initial_point1,initial_point2; //两个坐标点结构体,不搞数组了，免得报错
	cout << "请输入第1个初始点的坐标：" << endl;
	cin >> initial_point1.X >> initial_point1.Y ;
	cout << "请输入第2个初始点的坐标：" << endl;
	cin >> initial_point2.X >> initial_point2.Y;

	//测试结果：小数角-度分秒角度转化函数没有精度问题！
	//在某些地方，可以使用printf函数打印，可以主动设置保留小数位数
	coordinate_azimuth_angle[0] = twopoint_to_azimuth(initial_point1, initial_point2); //计算两个初始点构成的方位角

	//计算初始方位角，首尾方位角差值为180°，且为附和导线共用方法
	for (size_t k = 0; k < point_number+1; k++)
	{
		//方位角计算公式，未改正
		coordinate_azimuth_angle[k+1] = left_angle_Observation_values_dot[k] + coordinate_azimuth_angle[k] - 180; 
		if (coordinate_azimuth_angle[k + 1] > 360)
		{
			coordinate_azimuth_angle[k + 1] = coordinate_azimuth_angle[k + 1] - 360; //360度判定
		};

	//遍历一下初始方位角大小
	cout << "未改正的方位角为：" << endl;
	for (size_t i = 0; i < point_number + 1; i++)
	{
		DMS_angle test_temp_angle = angle_dot_to_angleDMS(coordinate_azimuth_angle[i]); //临时变量，转为度分秒角度
		cout << test_temp_angle.degree << "-"
			<< test_temp_angle.minute << "-"
			<< test_temp_angle.second << endl; //打印出来
	}

	//判断闭合差是否符合要求
	//算出闭合差，直接以绝对值形式
	double closing_error = abs(coordinate_azimuth_angle[point_number + 1] - coordinate_azimuth_angle[0] ); //这是怎么回事？
	DMS_angle TEST1 = angle_dot_to_angleDMS(coordinate_azimuth_angle[point_number + 1]);
	DMS_angle TEST2 = angle_dot_to_angleDMS(coordinate_azimuth_angle[0]);
	cout << "TEST1为："
		<< TEST1.degree << "-"
		<< TEST1.minute << "-"
		<< TEST1.second << endl; //打印出来
	cout << "TEST2为："
		<< TEST2.degree << "-"
		<< TEST2.minute << "-"
		<< TEST2.second << endl; //打印出来 
	//？？？为什么不需要减去180度？程序被干扰了？

	double allowable_value = 5 * sqrt(point_number); //闭合差允许值
	DMS_angle closing_error_MDS = angle_dot_to_angleDMS(closing_error); //闭合差转化为度分秒格式
	cout<<"闭合差为：" 
		<< closing_error_MDS.degree << "-"
		<< closing_error_MDS.minute << "-"
		<< closing_error_MDS.second << endl; //打印出来
	//判断闭合差是否符合要求
	//逻辑运算符简化条件
	if (closing_error_MDS.degree == 0 && closing_error_MDS.minute == 0 && closing_error_MDS.second < allowable_value)
	{
		cout << "闭合差大小符合要求" << endl;
	}
	else
	{
		cout << "闭合差大小不符合要求，看看哪里算错了" << endl;
	};

	


	//double plus_2pi = 0; //方位角超过360度次数计数，方便后面计算改正数(初始值为0)
	////计算每个点之间的坐标方位角
	

	////看一下计算出的方位角初始值
	//cout << "方位角初始值结果如下：" << endl;
	//for (size_t j = 0; j < point_number + 1; j++)
	//{
	//	DMS_angle coordinate_azimuth_angle_DMS = angle_dot_to_angleDMS(coordinate_azimuth_angle[j]);
	//	cout << coordinate_azimuth_angle_DMS.degree << "-"
	//		<< coordinate_azimuth_angle_DMS.minute << "-"
	//		<< coordinate_azimuth_angle_DMS.second << endl;
	//}

	////计算闭合差与最终改正数
	//double sum_left_angle = accumulate //使用accumulate函数，计算左角观测值累加值的和
	//(left_angle_Observation_values_dot.begin(), left_angle_Observation_values_dot.end(), 0); //计算左角观测值总和
	////变量：左角闭合差 公式：左角观测时累加和-180°乘以观测值数量+1
	//double left_angle_closing_error = sum_left_angle-180*(point_number+1)-360*plus_2pi;
	//vector<double>coordinate_azimuth_angle_after_correction(point_number + 1); //使用vector存储改正后的方位角

	////for循环逐一计算改正数，并加入以求得的坐标方位角中
	//double sum_after_correction = 0;//初始化累计改正数变量在循环之外
	//for (size_t i = 0; i < point_number + 1; i++)
	//{
	//	// 计算当前循环的改正数
	//	double current_correction = (left_angle_Observation_values_dot[i] * left_angle_closing_error / sum_left_angle);
	//	//累加到总改正数
	//	sum_after_correction += current_correction;
	//	//改正坐标方位角=原有坐标方位角+累计改正数
	//	coordinate_azimuth_angle_after_correction[i] = coordinate_azimuth_angle_after_correction[i] + sum_after_correction; 
	//}

	////一系列计算过后，看看改正后的坐标方位角如何？
	//cout << "改正后的方位角结果如下：" << endl;
	//for (size_t j = 0; j < point_number + 1; j++)
	//{
	//	DMS_angle coordinate_azimuth_angle_DMS = angle_dot_to_angleDMS(coordinate_azimuth_angle_after_correction[j]);
	//	cout << coordinate_azimuth_angle_DMS.degree << "-"
	//		<< coordinate_azimuth_angle_DMS.minute << "-"
	//		<< coordinate_azimuth_angle_DMS.second << endl;
	//}

	////输入距离数据并检查
	////vector动态数组，储存点与点之间距离数据
	////（按照规律，距离数据的数量为初始观测值数量-1）
	//vector<double>distance(point_number - 1); 
	////类似于前面的，同样的while无限循环输入并验证检查数据
	//while (true) {
	//	cout << "请输入距离数据：" << endl;
	//	for (size_t i = 0; i < point_number - 1; i++) //依次输入距离数据
	//	{
	//		cout << "输入第 " << i + 1 << " 个距离数据为（单位：M）：" << endl;
	//		cin >> distance[i];
	//	}
	//	//遍历输入，看看有问题吗？
	//	cout << "输入的距离数据如下：" << endl;
	//	for (size_t i = 0; i < point_number-1; i++)
	//	{
	//		printf("%f", distance[i]); //printf函数输出，看更多小数位
	//	}
	//	
	//};

	////下一步，根据距离以及坐标方位角，计算坐标变化量
	////声明coordinate_points结构体共point_number - 1个，储存坐标变化量
	//vector<coordinate_points> coordinate_delta(point_number - 1); 
	//for (size_t k = 0; k < point_number-1; k++) //for循环计算坐标变化量
	//{
	//	//坐标变化量计算，因为sin，cos只认弧度制，所以小数方位角要转化一下
	//	coordinate_delta[k].X = distance[k] * cos(angle_dot_to_radian(coordinate_azimuth_angle_after_correction[k + 1]));
	//	coordinate_delta[k].Y = distance[k] * sin(angle_dot_to_radian(coordinate_azimuth_angle_after_correction[k + 1]));
	//}
	//
	////计算坐标变化量的闭合差与最终改正数
	////计算coordinate_delta中所有X元素的总和以及Y元素的总和
	//double sum_of_X = accumulate(coordinate_delta.begin(), coordinate_delta.end(), 0.0,[](double total, const coordinate_points& cp) {return total + cp.X;});
	//double sum_of_Y = accumulate(coordinate_delta.begin(), coordinate_delta.end(), 0.0,[](double total, const coordinate_points& cp) {return total + cp.Y;});
	//double sum_distance = accumulate(distance.begin(), distance.end(), 0); //距离累加值，准备后续计算
	////声明coordinate_points型结构体，储存改正后的坐标变化量
	//vector<coordinate_points> coordinate_delta_after_correction(point_number - 1); 

	////for循环计算X与Y的改正值
	//double sum_correction_X = 0; //X坐标累计改正值，初始化为0
	//double sum_correction_Y = 0; //Y坐标累计改正值，初始化为0
	//for (size_t j = 0; j < point_number-1; j++)
	//{
	//	//X坐标与Y坐标的当前循环的改正数
	//	double current_correction_x = sum_of_X * distance[j] / sum_distance; 
	//	double current_correction_y = sum_of_Y * distance[j] / sum_distance;

	//	// 累加到总改正数
	//	sum_correction_X += current_correction_x;
	//	sum_correction_Y += current_correction_y;

	//	//改正坐标变化量为：原坐标变化量+累计改正数
	//	coordinate_delta_after_correction[j].X = coordinate_delta[j].X + sum_correction_X;
	//	coordinate_delta_after_correction[j].Y = coordinate_delta[j].Y + sum_correction_Y;

	//}

	////打印一下坐标变化量改正值
	//cout << "X与Y坐标改正数如下（格式:X Y）" << endl;
	//for (size_t k = 0; k < point_number-1; k++)
	//{
	//	printf("%f\t%f", coordinate_delta_after_correction[k].X, coordinate_delta_after_correction[k].Y);
	//}

	////最后一步！根据坐标变化量计算坐标！
	////声明结构体：储存最终所有未知点的坐标（左角观测值数量-1）
	//vector<coordinate_points> final_coordinates(point_number - 1);
	//double sum_delta_X = 0; //X坐标累计变化量，初始化为0
	//double sum_delta_Y = 0; //Y坐标累计变化量，初始化为0
	//for (size_t i = 0; i < point_number - 1; i++) //for循环计算最终坐标
	//{
	//	// 累加到总变化量
	//	sum_delta_X += coordinate_delta_after_correction[i].X;
	//	sum_delta_Y += coordinate_delta_after_correction[i].Y;

	//	//算出最终坐标
	//	final_coordinates[i].X = initial[2].X + sum_delta_X;
	//	final_coordinates[i].Y = initial[2].Y + sum_delta_Y;

	//	//算出来的坐标打印出来
	//	cout << "所有未知点的坐标如下（格式:X Y）" << endl;
	//	printf("%f\t%f", final_coordinates[i].X,final_coordinates[i].Y);
	//}

	return 0;
};


	//测试用的废代码：
	//测试一下转化小数的方法准确度如何
	//DMS_angle beta1 = { 180,16,46.06 }; //声明两个方位角（结构体）测试数据
	//DMS_angle beta2 = {312,10,55.52};
	//double F1 = azimuth_caculate(beta1, beta2, true)-180; //调用头文件中的函数，两角相加
	//printf("测试数据的计算结果为：%f",F1);

	//再测试一下两点计算方位角的函数（AI给我的atan2函数方案靠不靠谱？）
	//coordinate_points F1 = {46598.2590,43738.1167}; //两个已知点
	//coordinate_points F2 = {46410.1730,43644.6593};
	//double gamma = twopoint_to_azimuth(F1,F2); //算出方位角，并转化为小数角度
	//DMS_angle gamma_DMS = angle_dot_to_angleDMS(gamma);//再转化为度分秒
	//printf("测试数据点的方位角为：%f\n",gamma);
	//cout << "度分秒格式为：" << gamma_DMS.degree << "-" << gamma_DMS.minute << "-" << gamma_DMS.second << endl;
	//测试结果：靠谱，明天可以结合其他手稿和计算器进行进一步测试
	
	//测试一下转化函数好不好用(小数角度转化为度分秒精度损失如何)
	//DMS_angle test = angle_dot_to_angleDMS(coordinate_azimuth_angle[0]); 
	//printf("方位角小数部分：%f \n", coordinate_azimuth_angle[0]);
	//cout << "方位角度分秒" << test.degree << "-" << test.minute << "-" << test.second << endl;