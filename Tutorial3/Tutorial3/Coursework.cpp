#include "Coursework.h"

void Coursework::enterMark(void)
{
	do
	{
		std::cout << "Enter coursework " << assessmentNum + 1 << " result <0 - 100> = ";
		std::cin >> mark;
	} while ((mark < 0) || (mark > 100));
}

void Coursework::enterWeighting(void)
{
	do
	{
		std::cout << "Enter coursework " << assessmentNum + 1 << " weighting 0.1 or 0.2 = ";
		std::cin >> weighting;
	} while (!(weighting == 0.1 || weighting == 0.2));
}

void Coursework::enterTitle(void)
{
	std::cout << "Enter coursework " << assessmentNum + 1 << " title = ";
	std::cin >> title;
}