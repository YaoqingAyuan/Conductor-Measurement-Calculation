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

/*	1.4版本开发计划，需要增加的内容：
1.适配附和导线的情况（闭合导线为特殊的附和导线，尝试不用IF判断结构）
2.考虑到看不见点号+控制台界面的操作过于反人类，解决方案：
修改坐标结构体，将点号引入，同时一并重构输入输出结构(函数就行)，怎么方便可视化怎么来
尝试开发图形界面（可选，毕竟难度太大，工时太长）【做出来了，就当是1.5版本】
3.坐标的输出保留4位小数，度分秒角度输出保留2位小数（若有必要，封装专门的输出函数）
4.适配多种不同的测量标准（四等、三等、一级……），就只是选择不同的“坐标闭合指数”
一个switch结构秒了
5.考虑到填表的需求，将未改正的坐标变化量也给打印出来吧
*/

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
		//为了避免输出的负号与分隔号混淆，分隔用“(-)”
		DMS_angle_Output(left_angle_Observation_values[i]);
	}

	//录入初始点数据（人眼检查）
	vector<double>coordinate_azimuth_angle(point_number + 1); //使用vector存储方位角
	coordinate_points initial_point1, initial_point2; //两个坐标点结构体,不搞数组了，免得报错
	cout << "请输入第1个初始点的坐标：" << endl;
	cin >> initial_point1.X >> initial_point1.Y;
	cout << "请输入第2个初始点的坐标：" << endl;
	cin >> initial_point2.X >> initial_point2.Y;

	//测试结果：小数角-度分秒角度转化函数没有精度问题！
	//在某些地方，可以使用printf函数打印，可以主动设置保留小数位数
	coordinate_azimuth_angle[0] = twopoint_to_azimuth(initial_point1, initial_point2); //计算两个初始点构成的方位角

	//计算初始方位角，首尾方位角差值为180°，且为附和导线共用方法
	for (size_t k = 0; k < point_number; k++)
	{
		// 方位角计算公式，未改正
		double temp_azimuth_angle = left_angle_Observation_values_dot[k] + coordinate_azimuth_angle[k] - 180;

		// 方位角标准化：如果角度超过了360度，那么减去360度
		while (temp_azimuth_angle > 360) {
			temp_azimuth_angle -= 360;
		}
		while (temp_azimuth_angle < 0) {
			temp_azimuth_angle += 360;
		}

		coordinate_azimuth_angle[k + 1] = temp_azimuth_angle;
	}

	//遍历一下初始方位角大小
	cout << "未改正的方位角(DMS)为：" << endl;
	for (size_t i = 0; i < point_number + 1; i++)
	{
		DMS_angle test_temp_angle = angle_dot_to_angleDMS(coordinate_azimuth_angle[i]); //临时变量，转为度分秒角度
		DMS_angle_Output(test_temp_angle);
	}

	/*算出闭合差，看闭合差是否符合还要求
	发生什么事了？coordinate_azimuth_angle[point_number + 1]应该存储最后一个方位角的值，输出时却显示312.182055，与预期492.182055不符？
	查清楚了，原来还是数组定义的问题：我以为的coordinate_azimuth_angle第六个元素，其实是coordinate_azimuth_angle[5]*/
	//算出闭合差，算法：初始方位角和最终方位角理论上的差值应该是180度，因为象限的不同，会有±180的情况
	//但是绝对值可以抹平正负号，经过推导，不影响后续改正数正负号的情况（测试一下看看）
	double closing_error = abs(coordinate_azimuth_angle[point_number] - coordinate_azimuth_angle[0]) -180; 

	cout << "角度闭合差的大小为：" << endl;
	printf("%f,\n", closing_error);
	DMS_angle closing_error_DMS = angle_dot_to_angleDMS(closing_error); //闭合差转化为度分秒格式
	DMS_angle_Output(closing_error_DMS); //打印出来 
	double allowable_value = 5 * sqrt(point_number); //闭合差允许值

	//判断闭合差是否符合要求(直接对closing_error_MDS.second使用绝对值函数，方便后续算改正数)
	if (closing_error_DMS.degree == 0 && closing_error_DMS.minute == 0 && abs(closing_error_DMS.second) < allowable_value)
		//逻辑运算符简化判断条件
	{
		cout << "闭合差大小符合要求" << endl;
	}
	else
	{
		cout << "闭合差大小不符合要求，看看哪里算错了" << endl;
	};

	//下一步，计算方位角改正值
	//逻辑：第n（n>1）个方位角的改正值，要加上前面所有改正值的累加值
	double sum_after_correction = 0;//初始化累计改正数变量，声明在循环之外
	double sum_left_angle = accumulate //使用accumulate函数，计算左角观测值累加值的和
		(left_angle_Observation_values_dot.begin(), left_angle_Observation_values_dot.end(), 0); //计算左角观测值总和
	for (size_t i = 0; i < point_number ; i++)  //只有point_number个改正数，不要+1
		{
			// 计算当前循环的改正数
			double current_correction = left_angle_Observation_values_dot[i] * closing_error / sum_left_angle;
			sum_after_correction += current_correction; //累加到总改正数
			//改正坐标方位角：就地覆写原有的值（改为减号，这样遇到负的就会＋）
			coordinate_azimuth_angle[i + 1] = coordinate_azimuth_angle[i + 1] - sum_after_correction;
		}

	//再遍历一下方位角（）
	cout << "已改正的方位角(DMS)为：" << endl;
	for (size_t i = 0; i < point_number + 1; i++)
	{
		DMS_angle test_temp_angle = angle_dot_to_angleDMS(coordinate_azimuth_angle[i]); //临时变量，转为度分秒角度
		DMS_angle_Output(test_temp_angle);
	}

	//输入距离
	vector<double>distance(point_number - 1); //vector声明距离变量，数量少1
	cout << "请依次输入点之间的距离：" << endl;
	for (size_t k = 0; k < point_number - 1; k++)
	{
		cin >> distance[k];
	}
	//算出距离的累加值
	double sum_distance = accumulate(distance.begin(),distance.end(),0); //计算坐标变化量累加值
	vector<coordinate_points> delta(point_number - 1); //vector声明coordinate_points型结构体，当作坐标变化量

	//计算坐标变化量初始值
	for (size_t i = 0; i < point_number - 1; i++) 
	{
		//ΔX=距离*cos方位角，ΔY=距离*sin方位角（要转化为弧度）
		delta[i].X = distance[i] * cos(angle_dot_to_radian(coordinate_azimuth_angle[i + 1]));
		delta[i].Y = distance[i] * sin(angle_dot_to_radian(coordinate_azimuth_angle[i + 1]));
	}

	//输出未改正的坐标变化量
	cout << "未改正的坐标变化量为：" << endl;
	for (size_t j = 0; j < point_number - 1; j++)
	{
		//打印出坐标变化量（改正后的）
		printf("%.4f,%.4f\n", delta[j].X, delta[j].Y); //保留4位小数
	}


	//坐标变化量累加，算出闭合差
	double delta_X_closure_error = accumulate(delta.begin(), delta.end(), 0.0,
		[](double total, const coordinate_points& cp) {return total + cp.X; });
	double delta_Y_closure_error = accumulate(delta.begin(), delta.end(), 0.0,
		[](double total, const coordinate_points& cp) {return total + cp.Y; });
	cout << "X与Y的坐标闭合差为：" << endl;
	printf("%f %f\n", delta_X_closure_error, delta_Y_closure_error);

	//判断闭合差是否符合要求
	double accuracy_index = sum_distance / sqrt(pow(delta_X_closure_error, 2) + pow(delta_Y_closure_error, 2));
	cout << "坐标闭合指数为：" << accuracy_index << endl;
	if (accuracy_index>35000)
	{cout << "符合要求" << endl;}
	else
	{cout << "不符合要求，请检查计算是否出错" << endl;}

	//计算坐标变化量改正数，就地覆写原来的变化量
	for (size_t k = 0; k < point_number - 1; k++)
	{
		delta[k].X = delta[k].X - delta_X_closure_error * distance[k] / sum_distance;
		delta[k].Y = delta[k].Y - delta_Y_closure_error * distance[k] / sum_distance;
	}
	//遍历变量delta
	cout << "改正后的坐标变化量为：(格式ΔX,ΔY)" << endl;
	for (size_t j = 0; j < point_number - 1; j++)
	{
		//打印出坐标变化量（改正后的）
		printf("%.4f,%.4f\n", delta[j].X, delta[j].Y); 
	}

	//最后一步，计算出坐标
	vector<coordinate_points>final_coordinates(point_number - 1); //声明coordinate_points型结构体，储存最终坐标
	coordinate_points sum_delta; 
	sum_delta.X = 0, sum_delta.Y = 0; //累加坐标变化量,初始值为0
	for (size_t i = 0; i < point_number - 1; i++)
	{
		//将坐标变化量累加
		sum_delta.X += delta[i].X;
		sum_delta.Y += delta[i].Y;
		//计算出最终坐标
		final_coordinates[i].X = initial_point2.X + sum_delta.X;
		final_coordinates[i].Y = initial_point2.Y + sum_delta.Y;
	}

	//输出最终坐标（与初始2点对比，以防出错）
	cout << "最终坐标为：(格式ΔX,ΔY)" << endl;
	printf("初始点：%.4f,%.4f\n", initial_point2.X, initial_point2.Y);
	for (size_t i = 0; i < point_number - 1; i++)
	{
		printf("%.4f,%.4f\n", final_coordinates[i].X, final_coordinates[i].Y);
	}
	cout << "所有步骤均执行完毕" << endl;


	return 0;
};


