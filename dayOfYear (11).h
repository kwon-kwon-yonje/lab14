
// 2. 클래스1.h: 지난 실습에서 만든 클래스1 사용 및 변경
// -input: 매개변수를 std::istream&로, 기본값은 std::cin으로
// -입력연산자>>: input함수를 이용
// -print: 매개변수를 std::ostream&로, 기본값은 std::cout으로, 공백채움문자설정과 출력폭설정으로 변경하기 (멤버함수나 조작기 이용)
// -출력연산자<<: print함수를 이용
// -private을 protected로 

#pragma once
#include <iostream>
#include <cstdlib>

namespace kwonyonje2649061
{
	const int daysInMonth[13]{0,31,28,31,30,31,30,31,31,30,31,30,31};
	class dayOfYear
    {
	protected: 
    int month; 
	int day;  
	void testMonth() 
	{
		if (month < 1 || month > 12)
		{
			std::cout << "Invalid month\n";
			std::exit(1);
		}
	}
	void testDay()
	{
		if (day < 1 || day > daysInMonth[month])
		{
			std::cout << "Invalid day\n";
			std::exit(1);
		}
	}
	void updateDay()
	{
		while (day > daysInMonth[month])
		{
			day -= daysInMonth[month];
			++month;
			if (month > 12)
				month = 1;
		}
		while (day < 1)
		{
			--month;
			if (month < 1)
				month = 12;
			day += daysInMonth[month];
		}
	}
    public:
	dayOfYear(int m = 1, int d = 1):month{m}, day{d} 
	{
		testMonth();
		updateDay();
		testDay();
	}
	dayOfYear(const dayOfYear& copy): month{copy.month}, day{copy.day} {}
	dayOfYear(dayOfYear&& move) noexcept: month{move.month}, day{move.day} {}
    void input(std::istream& is = std::cin)
	{
		std::cout << "Enter month: ";
		is >> month; testMonth();
		std::cout << "Enter day: ";
    	is >> day;
    	updateDay();
    	testDay();
	}
	friend std::istream& operator>>(std::istream& is, dayOfYear& d)
	{
		d.input(is);
		return is;            
	}
	void setMonth(int m)
	{
		month = m;
		testMonth();
		updateDay();
		testDay();
	}
	void setDay(int d)
	{
		day = d;
		updateDay();
		testDay();
	}
	virtual void print(std::ostream& os = std::cout) const
	{
		switch(month)
		{
		case 1: os << "Jan. "; break;
		case 2: os << "Feb. "; break;
		case 3: os << "Mar. "; break;
		case 4: os << "Apr. "; break;
		case 5: os << "May. "; break;
		case 6: os << "Jun. "; break;
		case 7: os << "Jul. "; break;
		case 8: os << "Aug. "; break;
		case 9: os << "Sep. "; break;
		case 10: os << "Oct. "; break;
		case 11: os << "Nov. "; break;
		case 12: os << "Dec. "; break;
		} 
		os.fill('0'); os.width(2);
		os << day << "\n";
	}
	friend std::ostream& operator<<(std::ostream& os, const dayOfYear& d)
	{
		d.print(os);
		return os;
	}
	int getMonth() const {return month;}
	int getDay() const {return day;}
	dayOfYear& operator++() 
	{
		++day;
		this->updateDay();
		return *this;
	}
	dayOfYear operator++(int)
	{   
		dayOfYear temp{*this};
		++(*this);
		return temp;
	}
	dayOfYear& operator=(const dayOfYear& copy)
	{
		if (this != &copy)
		{
			month = copy.month;
			day = copy.day;
		}
		return *this;
	}
	dayOfYear& operator=(dayOfYear&& move) noexcept
	{
		if (this != &move)
		{
			month = move.month;
			day = move.day;
		}
		return *this;
	}
	friend bool operator==(const dayOfYear& d1, const dayOfYear& d2)
	{
		return d1.month == d2.month && d1.day == d2.day;
	}

// 1-6. 프렌드함수로 구현되어 있는 이항연산자 +는 날짜계산이 아니라 있는 그대로를 더했는데 이를 삭제하고 멤버함수로 이항연산자 +를 구현해봅시다. 
// 매개변수는 int, 1-5에서 구현한 복합할당연산자+=와 this를 이용하세요. 
	dayOfYear operator+(int a) const 
	{
		dayOfYear temp{*this};
		temp += a;
		return temp;
	}
	dayOfYear& operator+=(int d)
	{
		day += d;
		this->updateDay();
		return *this;
	}
	// 2. 클래스1.h: 지난 실습에서 만든 클래스에 다음을 추가

// -print함수를 가상으로 

// -가상소멸자


	virtual ~dayOfYear() {}

    };
}