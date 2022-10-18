#include "Exam.h"

void Exam::enterMark(void)
{
	do
	{
		std::cout << "Enter exam result <0-100> = ";
		std::cin >> mark;
	} while ((mark < 0) || (mark > 100));
}

void Exam::enterWeighting(void)
{
	setWeighting(weighting);
	std::cout << "Calculated exam weighting = " << weighting << std::endl;
}

void Exam::setWeighting(double examWeighting)
{
	weighting = examWeighting;
	std::cout << "Calculated exam weighting = " << weighting << std::endl;
}

void Exam::enterTitle(void)
{
	std::cout << "Enter exam title = ";
	std::cin >> title;
}