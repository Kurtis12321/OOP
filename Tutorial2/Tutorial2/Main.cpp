#include "Main.h"

void main()
{
	Module pMyModule = Module("<< OO Programming >>");

	pMyModule.addCourseworks();

	pMyModule.addExam();

	std::cout << "\nModule Mark: " << pMyModule.calculateModuleMark();

	getchar();
	getchar();
}





void Exam::enterMark()
{
	do
	{
		std::cout << "Enter exam result <0-100> = ";
		std::cin >> examMark;
	} while ((examMark < 0) || (examMark > 100));
}

void Exam::enterWeighting(double weighting)
{
	examWeighting = weighting;
	std::cout << "Calculated exam weighting = " << examWeighting << std::endl;
}

void Exam::enterTitle()
{
	std::cout << "Enter exam title = ";
	std::cin >> examTitle;
}




void Coursework::enterMark()
{
	do
	{
		std::cout << "Enter coursework " << courseworkNumber + 1 << " result <0 - 100> = ";
		std::cin >> courseworkMark;
	} while ((courseworkMark < 0) || (courseworkMark > 100));
}

void Coursework::enterWeighting()
{
	do
	{
		std::cout << "Enter coursework " << courseworkNumber + 1 << " weighting 0.1 or 0.2 = ";
		std::cin >> courseworkWeighting;
	} while (!(courseworkWeighting == 0.1 || courseworkWeighting == 0.2));
}

void Coursework::enterTitle()
{
	std::cout << "Enter coursework " << courseworkNumber + 1 << " title = ";
	std::cin >> courseworkTitle;
}

void Coursework::setCourseworkNumber(unsigned int number)
{
	courseworkNumber = number;
}




Module::Module(std::string title)
{
	std::cout << "Module: " << title << " created!" << std::endl << std::endl;
}

void Module::addCourseworks()
{
	Courseworks.clear();
	unsigned int numberOfCourseworks = 0;
	std::cout << "Enter number of courseworks = ";
	std::cin >> numberOfCourseworks;

	for (unsigned int i = 0; i < numberOfCourseworks; i++)
	{
		Courseworks.push_back(Coursework());
		Courseworks[i].setCourseworkNumber(i);
		Courseworks[i].enterTitle();
		Courseworks[i].enterWeighting();
		Courseworks[i].enterMark();
	}
}

void Module::addExam()
{
	exam.enterTitle();
	exam.enterMark();
	double examWeighting = 1;

	for (unsigned int i = 0; i < Courseworks.size(); i++)
	{
		examWeighting -= Courseworks[i].getWeighting();
	}

	exam.enterWeighting(examWeighting);
}

int Module::calculateModuleMark()
{
	moduleMark = 0;

	for (unsigned int i = 0; i < Courseworks.size(); i++)
	{
		moduleMark += Courseworks[i].getMark() * Courseworks[i].getWeighting();
	}

	moduleMark += exam.getMark() * exam.getWeighting();

	return moduleMark;
}
