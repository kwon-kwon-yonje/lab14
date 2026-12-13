#pragma once
#include "dayOfYear.h"

// 3. 클래스3.h: 클래스1을 공개적으로 상속하는 클래스3 정의
// 1의 본인이름학번의 네임스페이스 안에 클래스를 정의하고 멤버함수들도 모두 인라인으로 구현합니다. 
// private 
// -멤버 추가
// -추가한 멤버의 조건이 맞지 않을 경우 프로그램 종료하는 test멤버함수
// public 멤버함수
// -생성자: 모든 멤버변수 초기화, 기본값 설정, 클래스1 생성자 호출, test멤버함수 호출
// -접근함수들: 추가한 멤버 get, set함수
// -print(재정의)
// -출력연산자<<
// -입력연산자>>

namespace kwonyonje2649061
{
    class date : public dayOfYear
    {
        int year;
        void testYear()
        {
            if (year <= 0 )
            {
                std::cout<< "Invalid year\n";
                std::exit(1);
            }
        }
    public: 
        date( int y = 2026, int m = 1, int d = 1 ): dayOfYear{m,d}, year{y}{testYear();}
        int getYear() const {return year;}
        void setYear(int y) {year = y; testYear();}
// 3. 클래스3.h: 지난 실습에서 만든 클래스를 이용

// -print함수를 가상으로 

        virtual void print(std::ostream& os = std::cout) const override
        {
            os.width(4); os << year << " , ";
            dayOfYear::print(os);
        } 
        friend std::ostream& operator<<(std::ostream& os, const date& d)
        {
            d.print(os);
            return os;
        }
        friend std::istream& operator>>(std::istream& is, date& d)
        {
            std::cout << "Enter year: ";
            is >> d.year; d.testYear();
            is >> static_cast<dayOfYear&> (d);
            return is;            
        }
    };
}