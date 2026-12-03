#include "LockApplet.h"
#include "GUI/Modals/DeleteEntryModal.hpp"
#include "Utils/ImGuiUtils.h"
#include "Utils/StringUtils.h"
#include "Vault/VaultKeeper.h"

LockApplet::LockApplet(DeleteEntryModal& deleteEntryModal, ChangeNameModal& changeNameModal) : isOpen{ false }, changeLockPasswordModal(changeNameModal),
                                                             deleteEntryModal(deleteEntryModal)
{
}

LockApplet::~LockApplet()
{
}

void LockApplet::Open()
{
	isOpen = true;
}

void LockApplet::Close()
{
	isOpen = false;
}

void LockApplet::Render()
{
	addLockModal.Render();
	changeLockPasswordModal.Render();

	if (!isOpen)
		return;
	BeginVisibleChildWindow("##VaultEncryptor", ImVec2(617, 200), ImGuiChildFlags_Borders, ImGuiWindowFlags_MenuBar);

	if (ImGui::BeginMenuBar())
	{
		Text("Vault Locks");

		PadMenuItem("Close");
		if (ImGui::MenuItem("Close"))
			Close();

		ImGui::EndMenuBar();
	}

	int incrementEntry = -1;
	int decrementEntry = -1;

	constexpr auto flags = ImGuiTableFlags_RowBg | ImGuiTableFlags_BordersOuter | ImGuiTableFlags_BordersInnerV | ImGuiTableFlags_SizingFixedFit | ImGuiTableFlags_ScrollY;
	if (ImGui::BeginTable("HintEditor", 3, flags))
	{
		ImGui::TableSetupColumn("No.");
		ImGui::TableSetupColumn("Lock", ImGuiTableColumnFlags_WidthStretch);
		ImGui::TableSetupColumn("Actions");
		ImGui::TableHeadersRow();

		auto keeper = VaultKeeper::Get().GetDirectApi();

		int hintCount = keeper.GetHintCount();
		for (int i = 0; i < hintCount; ++i)
		{
			ImGui::PushID(i);
			ImGui::TableNextRow();

			ImGui::TableNextColumn();
			Text(StringUtils::ToStringNoAlloc(i + 1));

			ImGui::TableNextColumn();
			Text(keeper.GetHint(i));

			ImGui::SameLine();
			auto& style = ImGui::GetStyle();
			ImGui::Dummy(ImVec2(ImGui::GetContentRegionAvail().x - ImGui::GetFrameHeight() * 2.0f - style.ItemInnerSpacing.x - style.ItemSpacing.x, 0));
			ImGui::SameLine();

			if (i == 0)
				ImGui::BeginDisabled();
			if (ImGui::ArrowButton("##Up", ImGuiDir_Up))
				decrementEntry = i;
			if (i == 0)
				ImGui::EndDisabled();
			SameInnerLine();
			if (i == hintCount - 1)
				ImGui::BeginDisabled();
			if (ImGui::ArrowButton("##Down", ImGuiDir_Down))
				incrementEntry = i;
			if (i == hintCount - 1)
				ImGui::EndDisabled();

			ImGui::TableNextColumn();
			auto title = "Change";
			float width = 0;

			if (!keeper.IsKeyAssigned(i))
			{
				auto& style = ImGui::GetStyle();
				auto textSize = ImGui::CalcTextSize(title, nullptr, true);
				width = textSize.x + style.FramePadding.x * 2.0f;
				title = "Set";
			}

			if (ImGui::Button(title, ImVec2(width, 0)))
				changeLockPasswordModal.Open(i);
			SameInnerLine();
			if (ImGui::Button("Delete"))
				deleteEntryModal.Open(i, true);

			ImGui::PopID();
		}

		ImGui::TableNextRow();
		ImGui::TableNextColumn();
		ImGui::TableNextColumn();
		if (ImGui::Button("New Vault Lock"))
			addLockModal.Open();
		ImGui::TableNextColumn();
		ImGui::BeginDisabled();
		ImGui::Button("Change");
		SameInnerLine();
		ImGui::Button("Delete");
		ImGui::EndDisabled();

		ImGui::EndTable();
	}

	if (incrementEntry >= 0)
		VaultKeeper::Get().MoveHint(incrementEntry, true);
	if (decrementEntry >= 0)
		VaultKeeper::Get().MoveHint(decrementEntry, false);

	ImGui::EndChild();
}
