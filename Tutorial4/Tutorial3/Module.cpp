#include "Module.h"

Module::Module(std::string title)
{
	std::cout << "Module: " << title << " created!" << std::endl << std::endl;
}

void Module::addCourseworks(Coursework cw, int cwNum)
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

void Module::addExam(Exam exam)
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
