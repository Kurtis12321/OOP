#include "Module.h"

Module::Module(std::string title) : moduleMark(0.0)
{
	std::cout << "Module: " << title << " created!" << std::endl << std::endl;
}

Module::~Module()
{
	for (int i = 0; i < assessments.size(); i++)
	{
		delete assessments[i];
	}
	std::cout << "Module: " << title << " destroyed!" << std::endl << std::endl;
}

void Module::addAssessment(Assessment* pAssessment, int i)
{
	pAssessment->setAssessmentNumber(i);
	pAssessment->enterTitle();
	pAssessment->enterWeighting();
	pAssessment->enterMark();
	assessments.push_back(pAssessment);
}

void Module::addExam(Assessment* pAssessment)
{
	double examWeighting = 1.0;
	pAssessment->enterTitle();
	pAssessment->enterMark();
	for (int i = 0; i < assessments.size(); i++)
	{
		examWeighting -= assessments[i]->getWeighting();
	}
	pAssessment->setWeighting(examWeighting);
	assessments.push_back(pAssessment);
}

double Module::calculateModuleMark(void)
{
	moduleMark = 0;

	for (unsigned int i = 0; i < assessments.size(); i++)
	{
		moduleMark += assessments[i]->getMark() * assessments[i]->getWeighting();
	}

	std::cout << "Module Mark: " << moduleMark << std::endl << std::endl;
	return moduleMark;
}