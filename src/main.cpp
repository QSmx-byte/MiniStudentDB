#include <iostream>
using namespace std;

//显示菜单
void showMenu(){
	cout<<"===== Student DB =====" << endl;
	cout<<"1.Add student"<<endl;
	cout<<"2.Delete student"<<endl;
	cout<<"3.Update student"<<endl;
	cout<<"4.List students"<<endl;
	cout<<"0.Exit"<<endl;
	cout<<"Choose:";

}

int main(){
	int choice;
	do{
	   showMenu();
	   cin>>choice;
	   switch(choice){
		case 1:
			cout<<"Add student - to be implemented"<<endl;
			break;
		case 2:
			cout<<"Delete student - to be implemented"<<endl;
			break;
		case 3:
			cout<<"Update student - to be implemented"<<endl;
			break;
		case 4:
			cout<<"List students - to be implemented"<<endl;
			break;
		case 0:
			cout<<"Exiting..."<<endl;
			break;
		default:
			cout<<"Invalid choice, try again"<<endl;

	   }
	

	}while(choice!=0);
	return 0;

}

