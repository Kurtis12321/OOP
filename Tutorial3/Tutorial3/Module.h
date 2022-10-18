#ifndef MODULE_H
#define MODULE_H

#include "Assessment.h"
#include "Coursework.h"
#include "Exam.h"

class Module
{
private:
	double moduleMark;
	std::string moduleTitle;
	std::vector<Assessment> assessments;

public:
	Module(std::string title);
	~Module(void);

	void addAssessment(Assessment *pAssessment, int i);
	void addExam(Assessment *pAssessment);
	double calculateModuleMark();
};

#endif