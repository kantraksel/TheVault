#include "ChangePasswordModal.hpp"
#include "ChangeNameModal.hpp"
#include "App/ContentStore.h"
#include "Utils/ImGuiUtils.h"

ChangePasswordModal::ChangePasswordModal() : BaseIndexModal("Change Password"), isPasswordShown{false}
{
	nameInput.resize(256);
	pwdInput.resize(256);
}

void ChangePasswordModal::OnOpen()
{
	auto& store = ContentStore::Get();
	std::lock_guard lock(store.GetAccessLock());
	auto name = store.GetName(selectedIndex);

	memcpy_s(nameInput.data(), nameInput.size(), name.data(), name.size());
	if (nameInput.size() > name.size())
		nameInput[name.size()] = 0;

	auto password = store.GetName(selectedIndex);

	memcpy_s(pwdInput.data(), pwdInput.size(), password.data(), password.size());
	if (pwdInput.size() > password.size())
		pwdInput[password.size()] = 0;
}

void ChangePasswordModal::OnClose()
{
	memset(nameInput.data(), 0, nameInput.size());
	memset(pwdInput.data(), 0, pwdInput.size());
}

void ChangePasswordModal::OnRender()
{
	TextWidget("Name:");
	ImGui::SameLine();
	ImGui::InputText("##Name", nameInput.data(), nameInput.size() - 1, ImGuiInputTextFlags_EnterReturnsTrue | ImGuiInputTextFlags_NoUndoRedo);

	TextWidget("Password:");
	ImGui::SameLine();

	SetNextRightButtonAlign("*", true);
	if (firstFrameDraw)
		ImGui::SetKeyboardFocusHere();

	auto flags = ImGuiInputTextFlags_EnterReturnsTrue | ImGuiInputTextFlags_NoUndoRedo;
	if (!isPasswordShown)
		flags = flags | ImGuiInputTextFlags_Password;
	bool submit = ImGui::InputText("##Password", pwdInput.data(), pwdInput.size() - 1, flags);
	SameInnerLine();
	ImGui::Button("*");
	isPasswordShown = ImGui::IsItemHovered() && ImGui::IsMouseDown(ImGuiMouseButton_Left);
	ImGui::SetItemTooltip("Hold to show password");
	if (ImGui::Button("Change") || submit)
	{
		auto& store = ContentStore::Get();
		bool changed = false;
		auto name = std::string_view(nameInput.data());
		if (!name.empty())
		{
			store.SetName(selectedIndex, name);
			changed = true;
		}

		auto pwd = std::string_view(pwdInput.data());
		if (!pwd.empty())
		{
			store.SetText(selectedIndex, pwd);
			changed = true;
		}

		if (changed)
			Close();
	}
	ImGui::SameLine();
	if (ImGui::Button("Cancel"))
		Close();
}
