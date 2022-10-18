#ifndef COURSEWORK_H
#define COURSEWORK_H

#include "Assessment.h"

class Coursework : public Assessment
{
public:
	void enterMark(void);
	void enterWeighting(void);
	void enterTitle(void);
};

#endif // !COURSEWORK_H