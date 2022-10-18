#ifndef ASSESSMENT_H
#define ASSESSMENT_H

#include "Includes.h"

class Assessment
{
protected:
	int mark;
	double weighting;
	std::string title;
	int assessmentNum;
	
public:
	Assessment();
	
	virtual void enterMark(void) {}
	virtual void enterWeighting(void) {}
	virtual void enterTitle(void) {}
	virtual ~Assessment() = default;

	float getWeighting() { return weighting; }
	int getMark() { return mark; }
	std::string getTitle() { return title; }

	void setWeighting(double w) { weighting = w; }
	void setAssessmentNumber(int num) { assessmentNum = num; }
};

#endif
