#pragma once
#include <string>
#include "BaseIndexModal.hpp"

class ChangePasswordModal : public BaseIndexModal
{
public:
	ChangePasswordModal();

protected:
	void OnRender() override;
	void OnOpen() override;
	void OnClose() override;

	std::string nameInput;
	std::string pwdInput;
	bool isPasswordShown;
};
