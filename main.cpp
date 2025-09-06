#include <iostream>
#include <ctime>
#include <vector>
#include <unistd.h>

//c_str() to pass std::string -> const char*

std::string hiragana[] = { "零", "一", "二", 
			   "三", "四", "五", 
			   "六", "七", "八", 
			   "九", "十" };

void minToHiragana(int num){
	
	int unit = num%10;
	int teens = num/10;
	std::string result;

	// add teens first
	if(teens == 1)
		result += hiragana[10];
	else if (teens != 0) 
		result += hiragana[teens] + hiragana[10];
	
	// add units later (except 0)
	if(unit != 0)
		result += hiragana[unit];

	std::cout << result;
}

void hourToHiragana(int num){

	if(num == 0){ 
		std::cout << hiragana[0];
	} else {
		minToHiragana(num);	
	}
}

int main(){
	
	while(true){
		time_t timestamp = time(NULL);
		struct tm timeFull = *localtime(&timestamp);

		hourToHiragana(timeFull.tm_hour);
		std::cout << "時";
		minToHiragana(timeFull.tm_min);
		if (timeFull.tm_min != 0)
			std::cout << "分" << std::endl;
		else 
			std::cout << std::endl;

		sleep(60-timeFull.tm_sec);
	}
	
	return 0;
}	
