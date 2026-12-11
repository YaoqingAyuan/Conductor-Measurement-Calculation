#include<iostream>
#include <string>
#include <cmath> // 包含对数学函数的支持
#include <cstdio>
#include <vector>
#include <numeric>

#include"Angle_conversion_module.h"
#include"Point_angle_conversion_module.h"
using namespace std;

//9.12 输入一串度分秒左角观测值，经过一系列步骤，算出坐标
//const double PI = 3.14159265358979323846;//全局变量Π，转化的源头

int main()
{

	//变量：左角观测值数量，以此生成对应数量的数组
	int point_number;
	cout << "请输入总计需要的点的数量：" << endl;
	cin >> point_number; //手动输入数量（根据示意图）
	cout << "请依次输入几个左角观测值的度分秒结构：" << endl;
	vector<DMS_angle> left_angle_Observation_values(point_number); // 使用vector存储观测值
	vector<double>left_angle_Observation_values_dot(point_number);// 使用vector存储观测值-小数格式表示，用于后续计算

	//数据输入与检查
	while (true) { //先进入while循环（永不结束，输入yes后打破循环）
		//for循环输入左角观测值
		for (int i = 0; i < point_number; ++i) {
			cout << "输入第 " << i + 1 << " 个观测值（格式为：度 分 秒）：" << endl;
			//分别输入输入第i个元素的左角观测值的度分秒
			cin >> left_angle_Observation_values[i].degree >> left_angle_Observation_values[i].minute >> left_angle_Observation_values[i].second;
			//就地转化为小数表示，存入数组left_angle_Observation_values_dot的第i个元素中
			left_angle_Observation_values_dot[i] = angleDMS_to_angle_dot(left_angle_Observation_values[i]);
		}

		//遍历输出你输入的方位角，看看有问题吗？
		cout << "输入的左角观测值如下：" << endl;
		for (size_t i = 0; i < point_number; i++)
		{
			cout << left_angle_Observation_values[i].degree << "-"
				<< left_angle_Observation_values[i].minute << "-"
				<< left_angle_Observation_values[i].second << endl;
		}

		cout << "请检查左角观测值是否正确(yes/no)\n千万要输入正确，不然返回去要重新录数据" << endl;
		string response; //字符串变量
		cin >> response; //手动输入
		if (response == "yes")
		{
			cout << "开始计算" << endl;
			break; //打破循环，
		}
		else if (response == "no")
		{
			cout << "请再检查并重新输入数据" << endl;
			//虽然想开发检查出问题后返回去,然后只修正错误的功能
			// 但目前来看难度太大，输错了只能先重新从头录数据
		}
		else { //千万要输入正确，不然返回去要重新输入
			cout << "无效的输入，请重新输入yes或no" << endl;
		}
	};

	//开始录入初始点数据
	vector<double>coordinate_azimuth_angle(point_number + 1); //使用vector存储观测值
	coordinate_points initial[2]; //两个坐标点结构体，存储初始点坐标

	//类似于前面的while检查程序，输入两个初始点坐标
	while (true) {
		cout << "请输入两个初始点的坐标：" << endl;
		for (size_t i = 0; i < 2; i++)
		{
			cout << "输入第 " << i + 1 << " 个坐标（格式为：X Y）：" << endl;
			cin >> initial[i].X >> initial[i].Y;
		}
		//遍历输出你输入的坐标，看看有问题吗？
		cout << "输入的两点坐标如下：" << endl;
		for (size_t i = 0; i < 2; i++)
		{
			printf("%f\t%f \n", initial[i].X,initial[i].Y); //在这里打印完后换行
		}
		cout << "请检查坐标值是否正确(yes/no)\n千万要输入正确，不然要从头开始重新计算" << endl;
		string response; //字符串变量
		cin >> response; //手动输入
		if (response == "yes")
		{
			cout << "继续计算" << endl;
			break; //打破循环，
		}
		else if (response == "no")
		{
			cout << "请再检查并重新输入数据" << endl;
			//虽然想开发检查出问题后返回去,然后只修正错误的功能
			// 但目前来看难度太大，输错了只能先重新从头录数据
		}
		else { //千万要输入正确，不然返回去要重新输入
			cout << "无效的输入，请重新输入yes或no" << endl;
		}

	};
	//1.0版本到这里就出问题了！方位角都算错了，其他的也不说了
	 
	coordinate_azimuth_angle[0] = twopoint_to_azimuth(initial[0], initial[1]); //初始点的方位角
	double plus_2pi = 0; //方位角超过360度次数计数，方便后面计算改正数(初始值为0)
	//计算每个点之间的坐标方位角
	for (size_t k = 0; k < point_number+1; k++)
	{
		coordinate_azimuth_angle[k+1] = left_angle_Observation_values_dot[k] + coordinate_azimuth_angle[k] - 180; //方位角计算公式
		if (coordinate_azimuth_angle[k + 1] >= 360); //看是否大于360°，大于的话，减去360°
		{
			coordinate_azimuth_angle[k + 1] = coordinate_azimuth_angle[k + 1] - 360;
			plus_2pi++;//出现了这样的情况，变量plus_2pi加1
		}
		
	}

	//看一下计算出的方位角初始值
	cout << "方位角初始值结果如下：" << endl;
	for (size_t j = 0; j < point_number + 1; j++)
	{
		DMS_angle coordinate_azimuth_angle_DMS = angle_dot_to_angleDMS(coordinate_azimuth_angle[j]);
		cout << coordinate_azimuth_angle_DMS.degree << "-"
			<< coordinate_azimuth_angle_DMS.minute << "-"
			<< coordinate_azimuth_angle_DMS.second << endl;
	}

	//计算闭合差与最终改正数
	double sum_left_angle = accumulate //使用accumulate函数，计算左角观测值累加值的和
	(left_angle_Observation_values_dot.begin(), left_angle_Observation_values_dot.end(), 0); //计算左角观测值总和
	//变量：左角闭合差 公式：左角观测时累加和-180°乘以观测值数量+1
	double left_angle_closing_error = sum_left_angle-180*(point_number+1)-360*plus_2pi;
	vector<double>coordinate_azimuth_angle_after_correction(point_number + 1); //使用vector存储改正后的方位角

	//for循环逐一计算改正数，并加入以求得的坐标方位角中
	double sum_after_correction = 0;//初始化累计改正数变量在循环之外
	for (size_t i = 0; i < point_number + 1; i++)
	{
		// 计算当前循环的改正数
		double current_correction = (left_angle_Observation_values_dot[i] * left_angle_closing_error / sum_left_angle);
		//累加到总改正数
		sum_after_correction += current_correction;
		//改正坐标方位角=原有坐标方位角+累计改正数
		coordinate_azimuth_angle_after_correction[i] = coordinate_azimuth_angle_after_correction[i] + sum_after_correction; 
	}

	//一系列计算过后，看看改正后的坐标方位角如何？
	cout << "改正后的方位角结果如下：" << endl;
	for (size_t j = 0; j < point_number + 1; j++)
	{
		DMS_angle coordinate_azimuth_angle_DMS = angle_dot_to_angleDMS(coordinate_azimuth_angle_after_correction[j]);
		cout << coordinate_azimuth_angle_DMS.degree << "-"
			<< coordinate_azimuth_angle_DMS.minute << "-"
			<< coordinate_azimuth_angle_DMS.second << endl;
	}

	//输入距离数据并检查
	//vector动态数组，储存点与点之间距离数据
	//（按照规律，距离数据的数量为初始观测值数量-1）
	vector<double>distance(point_number - 1); 
	//类似于前面的，同样的while无限循环输入并验证检查数据
	while (true) {
		cout << "请输入距离数据：" << endl;
		for (size_t i = 0; i < point_number - 1; i++) //依次输入距离数据
		{
			cout << "输入第 " << i + 1 << " 个距离数据为（单位：M）：" << endl;
			cin >> distance[i];
		}
		//遍历输入，看看有问题吗？
		cout << "输入的距离数据如下：" << endl;
		for (size_t i = 0; i < point_number-1; i++)
		{
			printf("%f", distance[i]); //printf函数输出，看更多小数位
		}
		cout << "请检查距离是否正确(yes/no)\n千万要输入正确，不然要从头开始重新计算" << endl;
		string response; //字符串变量
		cin >> response; //手动输入
		if (response == "yes")
		{
			cout << "继续计算" << endl;
			break; //打破循环，
		}
		else if (response == "no")
		{
			cout << "请再检查并重新输入数据" << endl;
			//虽然想开发检查出问题后返回去,然后只修正错误的功能
			// 但目前来看难度太大，输错了只能先重新从头录数据
		}
		else { //千万要输入正确，不然返回去要重新输入
			cout << "无效的输入，请重新输入yes或no" << endl;
		}
	};

	//下一步，根据距离以及坐标方位角，计算坐标变化量
	//声明coordinate_points结构体共point_number - 1个，储存坐标变化量
	vector<coordinate_points> coordinate_delta(point_number - 1); 
	for (size_t k = 0; k < point_number-1; k++) //for循环计算坐标变化量
	{
		//坐标变化量计算，因为sin，cos只认弧度制，所以小数方位角要转化一下
		coordinate_delta[k].X = distance[k] * cos(angle_dot_to_radian(coordinate_azimuth_angle_after_correction[k + 1]));
		coordinate_delta[k].Y = distance[k] * sin(angle_dot_to_radian(coordinate_azimuth_angle_after_correction[k + 1]));
	}
	
	//计算坐标变化量的闭合差与最终改正数
	//计算coordinate_delta中所有X元素的总和以及Y元素的总和
	double sum_of_X = accumulate(coordinate_delta.begin(), coordinate_delta.end(), 0.0,[](double total, const coordinate_points& cp) {return total + cp.X;});
	double sum_of_Y = accumulate(coordinate_delta.begin(), coordinate_delta.end(), 0.0,[](double total, const coordinate_points& cp) {return total + cp.Y;});
	double sum_distance = accumulate(distance.begin(), distance.end(), 0); //距离累加值，准备后续计算
	//声明coordinate_points型结构体，储存改正后的坐标变化量
	vector<coordinate_points> coordinate_delta_after_correction(point_number - 1); 

	//for循环计算X与Y的改正值
	double sum_correction_X = 0; //X坐标累计改正值，初始化为0
	double sum_correction_Y = 0; //Y坐标累计改正值，初始化为0
	for (size_t j = 0; j < point_number-1; j++)
	{
		//X坐标与Y坐标的当前循环的改正数
		double current_correction_x = sum_of_X * distance[j] / sum_distance; 
		double current_correction_y = sum_of_Y * distance[j] / sum_distance;

		// 累加到总改正数
		sum_correction_X += current_correction_x;
		sum_correction_Y += current_correction_y;

		//改正坐标变化量为：原坐标变化量+累计改正数
		coordinate_delta_after_correction[j].X = coordinate_delta[j].X + sum_correction_X;
		coordinate_delta_after_correction[j].Y = coordinate_delta[j].Y + sum_correction_Y;

	}

	//打印一下坐标变化量改正值
	cout << "X与Y坐标改正数如下（格式:X Y）" << endl;
	for (size_t k = 0; k < point_number-1; k++)
	{
		printf("%f\t%f", coordinate_delta_after_correction[k].X, coordinate_delta_after_correction[k].Y);
	}

	//最后一步！根据坐标变化量计算坐标！
	//声明结构体：储存最终所有未知点的坐标（左角观测值数量-1）
	vector<coordinate_points> final_coordinates(point_number - 1);
	double sum_delta_X = 0; //X坐标累计变化量，初始化为0
	double sum_delta_Y = 0; //Y坐标累计变化量，初始化为0
	for (size_t i = 0; i < point_number - 1; i++) //for循环计算最终坐标
	{
		// 累加到总变化量
		sum_delta_X += coordinate_delta_after_correction[i].X;
		sum_delta_Y += coordinate_delta_after_correction[i].Y;

		//算出最终坐标
		final_coordinates[i].X = initial[2].X + sum_delta_X;
		final_coordinates[i].Y = initial[2].Y + sum_delta_Y;

		//算出来的坐标打印出来
		cout << "所有未知点的坐标如下（格式:X Y）" << endl;
		printf("%f\t%f", final_coordinates[i].X,final_coordinates[i].Y);
	}

	return 0;
};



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