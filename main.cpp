/*
项目名称：学生成绩管理系统
开发语言c++
功能：实现查阅，排序，增删改 ，持久化 
*/ 
#include<iostream>
#include<vector>
#include<string>
#include<fstream>
#include<algorithm> 
using namespace std;
struct Student{
	string id;
	string name;
	double score;
};
//实现持久化保存数据 
void saveTofile(const vector<Student>&students){ 
	ofstream outfile("data.txt");//读入数据 
	for(int i=0;i<students.size();i++){
		outfile<<students[i].id<<" "<<students[i].name<<" "<<students[i].score<<endl;
	}
	outfile.close();
}
//比较规则 
bool compareByScore(const Student& a,Student& b){
	return a.score>b.score;
}
int main()
{
	//动态数组students 
	vector<Student>students;
	//读取数据 
	ifstream infile("data.txt");
	if(infile.is_open()){
		Student s;
		while(infile>>s.id>>s.name>>s.score){
			students.push_back(s);
		}
		infile.close();
	}
	int choice=0;
//系统功能循环 
	while(true){
		cout<<"====学生成绩管理系统===="<<endl;
		cout<<"1.添加学生"<<endl;
		cout<<"2.显示全部"<<endl;
		cout<<"3.按学号删除"<<endl;
		cout<<"4.按学号修改成绩"<<endl;
		cout<<"5.排序"<<endl; 
		cout<<"0.退出"<<endl;
		cout<<"请输入选项：";
		cin>>choice; 
		//添加学生 
		if(choice==1){
		Student s;
		cout<<"请输入学号:";
		cin>>s.id;
		cout<<"请输入姓名:";
		cin>>s.name;
		cout<<"请输入成绩:";
		cin>>s.score;
		students.push_back(s);
		cout<<"添加成功"<<endl;
		saveTofile(students);
	    }
	    //显示全部学生 
		else if(choice==2){
	    	//判空 
	    	if(students.empty()){
	    		cout<<"暂时没有学生"<<endl;
			}else{
			for(int i=0;i<students.size();i++){
			cout<<students[i].id<<" "<<students[i].name<<" "<<students[i].score<<endl;		
			}
			}
			}
			//删除学生 
			else if(choice==3){
			string del_id;
			cout<<"请输入要删除的学生学号:";
			cin>>del_id;
			//初始found为假 ，进入循环判断是否满足条件，满足改为真 
			bool found=false;
			for(int i=0;i<students.size();i++){
				if(students[i].id==del_id){
					students.erase(students.begin()+i);
					found=true;
					break;
				}
			}
			if(found){
				cout<<"删除成功"<<endl;
				saveTofile(students);
			}else{
				cout<<"未找到该学生"<<endl; 
			}
			}
			//修改成绩 
			else if(choice==4){
				string mod_id;
				cout<<"请输入需要修改的学号:"<<endl;
				cin>>mod_id;
				bool found=false;
				//声明一个标记，记录i的位置方便后续检查 
				int found_index=-1;
				for(int i=0;i<students.size();i++){
					if(students[i].id==mod_id){
						cout<<"找到了，当前成绩是:"<<students[i].score<<endl;
						cout<<"请输入需要修改的成绩:";
						cin>>students[i].score;
						found=true;
						found_index=i;
						break;
					}
				}
				if(found){
					cout<<"成绩更改成功,当前成绩是:"<<students[found_index].score<<endl;
					saveTofile(students);
				}else{
					cout<<"成绩修改失败"<<endl;
				}
			}
			//对成绩排序 
			else if(choice==5){
				sort(students.begin(),students.end(),compareByScore);
				cout<<"排序完成"<<endl;
				saveTofile(students);
			}else if(choice==0){
			cout<<"再见"<<endl;
			break;
		}else{
			cout<<"输入数据无效";
		}
	}
	return 0;
 } 
