#include "Exam.h"

void Exam::enterMark()
{
	do
	{
		std::cout << "Enter exam result <0-100> = ";
		std::cin >> mark;
	} while ((mark < 0) || (mark > 100));
}

void Exam::enterWeighting(double weightingA)
{
	weighting = weightingA;
	std::cout << "Calculated exam weighting = " << weighting << std::endl;
}

void Exam::enterTitle()
{
	std::cout << "Enter exam title = ";
	std::cin >> title;
}