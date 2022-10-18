#ifndef ASSESSMENT_H
#define ASSESSMENT_H

#include "Includes.h"

class Assessment
{
protected:
	int mark;
	double weighting;
	std::string title;

public:

	virtual void enterMark();
	virtual void enterWeighting();
	virtual void enterTitle();

	void getWeighting();
	void getMark();
	void getTitle();
};

#endif
