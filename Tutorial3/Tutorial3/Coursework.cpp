#include "Coursework.h"

void Coursework::enterMark()
{
	do
	{
		std::cout << "Enter coursework " << courseworkNumber + 1 << " result <0 - 100> = ";
		std::cin >> mark;
	} while ((mark < 0) || (mark > 100));
}

void Coursework::enterWeighting()
{
	do
	{
		std::cout << "Enter coursework " << courseworkNumber + 1 << " weighting 0.1 or 0.2 = ";
		std::cin >> weighting;
	} while (!(weighting == 0.1 || courseworkWeighting == 0.2));
}

void Coursework::enterTitle()
{
	std::cout << "Enter coursework " << courseworkNumber + 1 << " title = ";
	std::cin >> title;
}