#include <iostream>

using namespace std;

int processArgument(char* arg){
	cout << "We have an argument" << endl;

	char inputArg = *arg;
	cout << "hi" << endl;
	switch(inputArg){
		case 'h':
			cout << "Welcome to the help menu" << endl;
		break;
	}
	return 0;
}

int main(int argc, char* argv[]){ //arguments into main
	
	if(argc > 1){
		processArgument(argv[argc]);
		return 0;
	}

	cout << "We have no argument" << endl;
	return 1;
}
