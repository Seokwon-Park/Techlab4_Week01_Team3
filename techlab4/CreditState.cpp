#include "CreditState.h"

#include <iostream>

CreditState::CreditState()
{}

CreditState::~CreditState()
{}

void CreditState::Init()
{
	std::cout << "this is Credit" << std::endl;
}

void CreditState::Update(float t)
{}

void CreditState::Render(URenderer & renderer)
{}

void CreditState::Exit()
{}

void CreditState::Pause(bool pPause)
{}
