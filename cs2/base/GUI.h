#pragma once

#include "../Language.h"
#include "../Globals.h"

#include "Cheats.h"
#include "Render.hpp"
#include "MenuConfig.hpp"
#include "../utils/ConfigMenu.hpp"
#include "../utils/ConfigSaver.hpp"


void setStyles() {

	ImGuiStyle* style = &ImGui::GetStyle();

	style->WindowPadding = ImVec2(0, 0);
	style->WindowRounding = 12.0f;
	style->ChildRounding = 9.0f;
	style->FramePadding = ImVec2(10, 8);
	style->FrameRounding = 6.0f;
	style->ItemSpacing = ImVec2(10, 9);
	style->ItemInnerSpacing = ImVec2(8, 6);
	style->IndentSpacing = 22.0f;
	style->ScrollbarSize = 9.0f;
	style->ScrollbarRounding = 8.0f;
	style->GrabMinSize = 8.0f;
	style->GrabRounding = 6.0f;
	style->WindowBorderSize = 1.0f;
	style->ChildBorderSize = 1.0f;
	style->FrameBorderSize = 0.0f;

	const ImVec4 bg = ImVec4(0.035f, 0.047f, 0.067f, 1.00f);
	const ImVec4 panel = ImVec4(0.055f, 0.071f, 0.096f, 1.00f);
	const ImVec4 control = ImVec4(0.085f, 0.106f, 0.137f, 1.00f);
	const ImVec4 accent = ImVec4(0.20f, 0.72f, 0.88f, 1.00f);
	style->Colors[ImGuiCol_Text] = ImVec4(0.88f, 0.92f, 0.96f, 1.00f);
	style->Colors[ImGuiCol_TextDisabled] = ImVec4(0.40f, 0.47f, 0.55f, 1.00f);
	style->Colors[ImGuiCol_WindowBg] = bg;
	style->Colors[ImGuiCol_ChildBg] = panel;
	style->Colors[ImGuiCol_PopupBg] = ImVec4(0.06f, 0.08f, 0.11f, 0.98f);
	style->Colors[ImGuiCol_Border] = ImVec4(0.23f, 0.30f, 0.38f, 0.45f);
	style->Colors[ImGuiCol_BorderShadow] = ImVec4(0, 0, 0, 0);
	style->Colors[ImGuiCol_FrameBg] = control;
	style->Colors[ImGuiCol_FrameBgHovered] = ImVec4(0.12f, 0.16f, 0.21f, 1.00f);
	style->Colors[ImGuiCol_FrameBgActive] = ImVec4(0.13f, 0.22f, 0.28f, 1.00f);
	style->Colors[ImGuiCol_TitleBg] = bg;
	style->Colors[ImGuiCol_TitleBgCollapsed] = bg;
	style->Colors[ImGuiCol_TitleBgActive] = bg;
	style->Colors[ImGuiCol_MenuBarBg] = panel;
	style->Colors[ImGuiCol_ScrollbarBg] = bg;
	style->Colors[ImGuiCol_ScrollbarGrab] = ImVec4(0.20f, 0.27f, 0.34f, 1.00f);
	style->Colors[ImGuiCol_ScrollbarGrabHovered] = ImVec4(0.29f, 0.41f, 0.49f, 1.00f);
	style->Colors[ImGuiCol_ScrollbarGrabActive] = accent;
	style->Colors[ImGuiCol_CheckMark] = accent;
	style->Colors[ImGuiCol_SliderGrab] = ImVec4(0.12f, 0.55f, 0.70f, 1.00f);
	style->Colors[ImGuiCol_SliderGrabActive] = accent;
	style->Colors[ImGuiCol_Button] = control;
	style->Colors[ImGuiCol_ButtonHovered] = ImVec4(0.12f, 0.18f, 0.23f, 1.00f);
	style->Colors[ImGuiCol_ButtonActive] = ImVec4(0.10f, 0.34f, 0.43f, 1.00f);
	style->Colors[ImGuiCol_Header] = ImVec4(0.09f, 0.17f, 0.21f, 1.00f);
	style->Colors[ImGuiCol_HeaderHovered] = ImVec4(0.11f, 0.28f, 0.35f, 1.00f);
	style->Colors[ImGuiCol_HeaderActive] = ImVec4(0.13f, 0.40f, 0.50f, 1.00f);
	style->Colors[ImGuiCol_Separator] = ImVec4(0.20f, 0.27f, 0.34f, 0.65f);
	style->Colors[ImGuiCol_SeparatorHovered] = accent;
	style->Colors[ImGuiCol_SeparatorActive] = accent;
	style->Colors[ImGuiCol_ResizeGrip] = ImVec4(0.20f, 0.72f, 0.88f, 0.20f);
	style->Colors[ImGuiCol_ResizeGripHovered] = ImVec4(0.20f, 0.72f, 0.88f, 0.65f);
	style->Colors[ImGuiCol_ResizeGripActive] = accent;
	style->Colors[ImGuiCol_Tab] = control;
	style->Colors[ImGuiCol_TabHovered] = ImVec4(0.12f, 0.28f, 0.35f, 1.00f);
	style->Colors[ImGuiCol_TabActive] = ImVec4(0.10f, 0.21f, 0.27f, 1.00f);
	style->Colors[ImGuiCol_PlotLines] = accent;
	style->Colors[ImGuiCol_PlotLinesHovered] = ImVec4(0.40f, 0.90f, 1.00f, 1.00f);
	style->Colors[ImGuiCol_PlotHistogram] = ImVec4(0.12f, 0.55f, 0.70f, 1.00f);
	style->Colors[ImGuiCol_PlotHistogramHovered] = accent;
	style->Colors[ImGuiCol_TextSelectedBg] = ImVec4(0.20f, 0.72f, 0.88f, 0.35f);

	if (MenuConfig::MaxFrameRate) Gui.delayticks = (1000000 / MenuConfig::MaxFrameRate) - 5000;
	else Gui.delayticks = 0;
}

void Cheats::Menu()
{
	//ImGui::ShowMetricsWindow();
	static int active_tab = KmBox::type == "None" ? 2 : 0;

	static int active_sub_tab = 0;

	static bool IsMenuInit = false;

	if (!IsMenuInit)
	{
		setStyles();
		IsMenuInit = true;
	}

	ImGui::GetIO().Fonts->Fonts[0];

	ImGui::SetNextWindowSize({ globalVars::windowx, globalVars::windowy }, ImGuiCond_Always);
	ImGui::SetNextWindowPos(ImGui::GetMainViewport()->GetCenter(), ImGuiCond_Once, ImVec2(0.5f, 0.5f));
	ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(8, 8));
	ImGui::Begin("CS 2 / DMA", nullptr, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoSavedSettings);
	{
		const float sidebarWidth = 184.0f;
		ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(14, 12));
		ImGui::BeginChild("Sidebar", ImVec2(sidebarWidth, globalVars::windowy - 16.0f), true, ImGuiWindowFlags_NoScrollbar);
		{
			ImGui::SetCursorPos(ImVec2(18, 19));
			ImGui::GetWindowDrawList()->AddCircleFilled(ImVec2(ImGui::GetWindowPos().x + 27, ImGui::GetWindowPos().y + 30), 8.0f, IM_COL32(51, 184, 221, 255));
			ImGui::GetWindowDrawList()->AddText(ImVec2(ImGui::GetWindowPos().x + 45, ImGui::GetWindowPos().y + 17), IM_COL32(235, 243, 250, 255), "CS2 - IvanAcoola");
			ImGui::GetWindowDrawList()->AddText(ImVec2(ImGui::GetWindowPos().x + 45, ImGui::GetWindowPos().y + 36), IM_COL32(113, 132, 150, 255), "DMA  /  OVERLAY");
			ImGui::SetCursorPosY(72);
			ImGui::Separator();
			ImGui::Dummy(ImVec2(1, 8));

			auto navItem = [&](const char* label, int tab) {
				const bool selected = active_tab == tab;
				ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 7.0f);
				ImGui::PushStyleColor(ImGuiCol_Button, selected ? ImVec4(0.09f, 0.26f, 0.32f, 1.0f) : ImVec4(0, 0, 0, 0));
				ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.10f, 0.18f, 0.23f, 1.0f));
				ImGui::PushStyleColor(ImGuiCol_Text, selected ? ImVec4(0.45f, 0.87f, 0.97f, 1.0f) : ImVec4(0.68f, 0.74f, 0.81f, 1.0f));
				if (ImGui::Button(label, ImVec2(-12, 38))) active_tab = tab;
				if (selected) {
					const ImVec2 min = ImGui::GetItemRectMin();
					const ImVec2 max = ImGui::GetItemRectMax();
					ImGui::GetWindowDrawList()->AddRectFilled(ImVec2(min.x, min.y + 7), ImVec2(min.x + 3, max.y - 7), IM_COL32(51, 184, 221, 255), 2.0f);
				}
				ImGui::PopStyleColor(3);
				ImGui::PopStyleVar();
			};

			if (KmBox::type != "None") {
				navItem(lang.tab_aimbot.c_str(), 0);
				navItem(lang.tab_trigger.c_str(), 1);
			}
			navItem(lang.tab_visuals.c_str(), 2);
			navItem(lang.tab_radar.c_str(), 3);
			navItem(lang.tab_settings.c_str(), 4);
			navItem(lang.tab_config.c_str(), 5);

			ImGui::SetCursorPosY(globalVars::windowy - 108);
			ImGui::Separator();
			ImGui::Dummy(ImVec2(1, 5));
			ImGui::SetCursorPosX(14);
			ImGui::TextDisabled("INTERFACE LANGUAGE");
			ImGui::SetCursorPosX(14);
			ImGui::SetNextItemWidth(sidebarWidth - 54.0f);
			if (ImGui::Combo("##language", &MenuConfig::SelectedLanguage, lang.utilities_langselect, IM_ARRAYSIZE(lang.utilities_langselect))) {
				if (MenuConfig::SelectedLanguage == 0) lang.english();
				else if (MenuConfig::SelectedLanguage == 1) lang.chineese();
			}

		}
		ImGui::EndChild();
		ImGui::PopStyleVar();
		ImGui::SameLine();
		const float contentWidth = globalVars::windowx - sidebarWidth - ImGui::GetStyle().ItemSpacing.x - 16.0f;
		ImGui::BeginChild("Content", ImVec2(contentWidth, globalVars::windowy - 16.0f), true);
		{
			const char* pageTitle = active_tab == 0 ? lang.tab_aimbot.c_str() : active_tab == 1 ? lang.tab_trigger.c_str() : active_tab == 2 ? lang.tab_visuals.c_str() : active_tab == 3 ? lang.tab_radar.c_str() : active_tab == 4 ? lang.tab_settings.c_str() : lang.tab_config.c_str();
			ImGui::SetCursorPos(ImVec2(22, 16));
			ImGui::TextDisabled("CONTROL PANEL  /  CS2");
			ImGui::SetCursorPos(ImVec2(22, 33));
			ImGui::Text("%s", pageTitle);
			ImGui::SameLine(contentWidth - 155.0f);
			ImGui::TextColored(ImVec4(0.35f, 0.83f, 0.91f, 1.0f), "%s", KmBox::type == "None" ? "READY" : "DEVICE CONNECTED");
			ImGui::SetCursorPosY(68);
			ImGui::Separator();
			ImGui::SetCursorPosY(82);
			ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(20, 14));
			ImGui::BeginChild("PageBody", ImVec2(0, 0), false);
			if (active_tab == 0) { // Aimbot
				Gui.MyCheckBox(lang.aimbot_enable.c_str(), &MenuConfig::AimBot);
			
				if (MenuConfig::AimBot) {
					ImGui::SameLine();
					Gui.MyCheckBox(lang.aimbot_showaimfov.c_str(), &MenuConfig::ShowAimFovRange);
					Gui.MyCheckBox(lang.aimbot_recolcontrol.c_str(), &AimControl::RecoilControl);
					if (MenuConfig::ShowAimFovRange) {
						ImGui::SameLine();
						ImGui::ColorEdit4(lang.aimbot_aimfovcolor.c_str(), reinterpret_cast<float*>(&MenuConfig::AimFovRangeColor), ImGuiColorEditFlags_NoInputs);
					}

					if (ImGui::Combo(lang.aimbot_hotkey.c_str(), &MenuConfig::AimBotHotKey, lang.aimbot_hotkeyselect, IM_ARRAYSIZE(lang.aimbot_hotkeyselect)))
					{
						AimControl::SetHotKey(MenuConfig::AimBotHotKey);
					}

					Gui.MyCheckBox(lang.aimbot_autoshot.c_str(), &AimControl::AutoShot);

					ImGui::SameLine();

					Gui.MyCheckBox(lang.aimbot_visiblecheck.c_str(), &MenuConfig::VisibleCheck);

					ImGui::SameLine();

					Gui.MyCheckBox(lang.aimbot_ignoreonshot.c_str(), &AimControl::ignoreOnShot);

					float FovMin = 0.1f, FovMax = 89.f;

					ImGui::Separator();

					if (ImGui::Button(lang.aimbot_rifles.c_str(), ImVec2(70, 30))) active_sub_tab = 0;
					ImGui::SameLine();
					if(ImGui::Button(lang.aimbot_pistols.c_str(), ImVec2(70, 30))) active_sub_tab = 1;
					ImGui::SameLine();
					if (ImGui::Button(lang.aimbot_snipers.c_str(), ImVec2(70, 30))) active_sub_tab = 2;
					ImGui::SameLine();
					if (ImGui::Button(lang.aimbot_shotguns.c_str(), ImVec2(70, 30))) active_sub_tab = 3;
					ImGui::SameLine();
					if(ImGui::Button(lang.aimbot_other.c_str(), ImVec2(70, 30))) active_sub_tab = 4;

					float SmoothMin, SmoothMax;
					SmoothMin = 1.2f; SmoothMax = 10.f;

					if (active_sub_tab == 0) { // rifles
						ImGui::SetNextItemWidth(280.0f);
						Gui.SliderScalarEx1(lang.aimbot_fov.c_str(), ImGuiDataType_Float, &AimControl::AimFovRifles, &FovMin, &FovMax, "%.1f", ImGuiSliderFlags_None);

						ImGui::SetNextItemWidth(280.0f);
						Gui.SliderScalarEx1(lang.aimbot_smooth.c_str(), ImGuiDataType_Float, &AimControl::SmoothRifles, &SmoothMin, &SmoothMax, "%.1f", ImGuiSliderFlags_None);

						if (ImGui::Combo(lang.aimbot_posrifles.c_str(), &MenuConfig::AimPositionRifles, lang.aimbot_posselect, IM_ARRAYSIZE(lang.aimbot_posselect)))
						{
							switch (MenuConfig::AimPositionRifles)
							{
							case 0:
								MenuConfig::AimPositionIndexRifles = BONEINDEX::head;
								break;
							case 1:
								MenuConfig::AimPositionIndexRifles = BONEINDEX::neck_0;
								break;
							case 2:
								MenuConfig::AimPositionIndexRifles = BONEINDEX::spine_1;
								break;
							default:
								break;
							}
						}
					}
					else if (active_sub_tab == 1) { // pistols
						ImGui::SetNextItemWidth(280.0f);
						Gui.SliderScalarEx1(lang.aimbot_fov.c_str(), ImGuiDataType_Float, &AimControl::AimFovPistols, &FovMin, &FovMax, "%.1f", ImGuiSliderFlags_None);

						ImGui::SetNextItemWidth(280.0f);
						Gui.SliderScalarEx1(lang.aimbot_smooth.c_str(), ImGuiDataType_Float, &AimControl::SmoothPistols, &SmoothMin, &SmoothMax, "%.1f", ImGuiSliderFlags_None);

						if (ImGui::Combo(lang.aimbot_pospis.c_str(), &MenuConfig::AimPositionPistol, lang.aimbot_posselect, IM_ARRAYSIZE(lang.aimbot_posselect)))
						{
							switch (MenuConfig::AimPositionPistol)
							{
							case 0:
								MenuConfig::AimPositionIndexPistol = BONEINDEX::head;
								break;
							case 1:
								MenuConfig::AimPositionIndexPistol = BONEINDEX::neck_0;
								break;
							case 2:
								MenuConfig::AimPositionIndexPistol = BONEINDEX::spine_1;
								break;
							default:
								break;
							}
						}
					}
					else if (active_sub_tab == 2) { // snipers
						ImGui::SetNextItemWidth(280.0f);
						Gui.SliderScalarEx1(lang.aimbot_fov.c_str(), ImGuiDataType_Float, &AimControl::AimFovSnipers, &FovMin, &FovMax, "%.1f", ImGuiSliderFlags_None);

						ImGui::SetNextItemWidth(280.0f);
						Gui.SliderScalarEx1(lang.aimbot_smooth.c_str(), ImGuiDataType_Float, &AimControl::SmoothSnipers, &SmoothMin, &SmoothMax, "%.1f", ImGuiSliderFlags_None);


						if (ImGui::Combo(lang.aimbot_possn.c_str(), &MenuConfig::AimPositionSniper, lang.aimbot_posselect, IM_ARRAYSIZE(lang.aimbot_posselect)))
						{
							switch (MenuConfig::AimPositionSniper)
							{
							case 0:
								MenuConfig::AimPositionIndexSniper = BONEINDEX::head;
								break;
							case 1:
								MenuConfig::AimPositionIndexSniper = BONEINDEX::neck_0;
								break;
							case 2:
								MenuConfig::AimPositionIndexSniper = BONEINDEX::spine_1;
								break;
							default:
								break;
							}
						}
					}
					else if (active_sub_tab == 3) { // shotguns
						ImGui::SetNextItemWidth(280.0f);
						Gui.SliderScalarEx1(lang.aimbot_fov.c_str(), ImGuiDataType_Float, &AimControl::AimFovShotguns, &FovMin, &FovMax, "%.1f", ImGuiSliderFlags_None);

						ImGui::SetNextItemWidth(280.0f);
						Gui.SliderScalarEx1(lang.aimbot_smooth.c_str(), ImGuiDataType_Float, &AimControl::SmoothShotguns, &SmoothMin, &SmoothMax, "%.1f", ImGuiSliderFlags_None);


						if (ImGui::Combo(lang.aimbot_posshotguns.c_str(), &MenuConfig::AimPositionShotguns, lang.aimbot_posselect, IM_ARRAYSIZE(lang.aimbot_posselect)))
						{
							switch (MenuConfig::AimPositionShotguns)
							{
							case 0:
								MenuConfig::AimPositionIndexShotGuns = BONEINDEX::head;
								break;
							case 1:
								MenuConfig::AimPositionIndexShotGuns = BONEINDEX::neck_0;
								break;
							case 2:
								MenuConfig::AimPositionIndexShotGuns = BONEINDEX::spine_1;
								break;
							default:
								break;
							}
						}
					}
					else if (active_sub_tab == 4) { // other
						ImGui::SetNextItemWidth(280.0f);
						Gui.SliderScalarEx1(lang.aimbot_fov.c_str(), ImGuiDataType_Float, &AimControl::AimFov, &FovMin, &FovMax, "%.1f", ImGuiSliderFlags_None);

						ImGui::SetNextItemWidth(280.0f);
						Gui.SliderScalarEx1(lang.aimbot_smooth.c_str(), ImGuiDataType_Float, &AimControl::Smooth, &SmoothMin, &SmoothMax, "%.1f", ImGuiSliderFlags_None);
						if (ImGui::Combo(lang.aimbot_posdef.c_str(), &MenuConfig::AimPosition, lang.aimbot_posselect, IM_ARRAYSIZE(lang.aimbot_posselect)))
						{
							switch (MenuConfig::AimPosition)
							{
							case 0:
								MenuConfig::AimPositionIndex = BONEINDEX::head;
								break;
							case 1:
								MenuConfig::AimPositionIndex = BONEINDEX::neck_0;
								break;
							case 2:
								MenuConfig::AimPositionIndex = BONEINDEX::spine_1;
								break;
							default:
								break;
							}
						}
					}

					ImGui::Separator();
				}
			}
			else if (active_tab == 1) { // TriggerBot
				Gui.MyCheckBox(lang.trigger_enable.c_str(), &MenuConfig::TriggerBot);
				if (MenuConfig::TriggerBot) {
					DWORD TriggerDelayMin = 0, TriggerDelayMax = 250;
					ImGui::SetNextItemWidth(280.0f);
					Gui.SliderScalarEx1(lang.trigger_delay.c_str(), ImGuiDataType_U32, &TriggerBot::TriggerDelay, &TriggerDelayMin, &TriggerDelayMax, "%d", ImGuiSliderFlags_None);
					if (ImGui::Combo(lang.trigger_hotkey.c_str(), &MenuConfig::TriggerHotKey, lang.trigger_hotkeyselect, IM_ARRAYSIZE(lang.trigger_hotkeyselect)))
					{
						TriggerBot::SetHotKey(MenuConfig::TriggerHotKey);
					}
					if (ImGui::Combo(lang.trigger_mode.c_str(), &MenuConfig::TriggerMode, lang.trigger_onkeyselect, IM_ARRAYSIZE(lang.trigger_onkeyselect)))
					{
						TriggerBot::SetMode(MenuConfig::TriggerMode);
					}
				}
			}
			else if (active_tab == 2) { // Visuals
				Gui.MyCheckBox(lang.visuals_showbox.c_str(), &MenuConfig::ShowBoxESP);
				//ImGui::SameLine();
				if (MenuConfig::ShowBoxESP) {
					ImGui::SameLine();
					ImGui::ColorEdit4(lang.visuals_boxcolor.c_str(), reinterpret_cast<float*>(&MenuConfig::BoxColor), ImGuiColorEditFlags_NoInputs);
					ImGui::Combo(lang.visuals_boxtype.c_str(), &MenuConfig::BoxType, lang.visuals_boxtypeselect, IM_ARRAYSIZE(lang.visuals_boxtypeselect));
				}
				ImGui::Separator();
				Gui.MyCheckBox(lang.visuals_showbone.c_str(), &MenuConfig::ShowBoneESP);
				if (MenuConfig::ShowBoneESP) {
					ImGui::SameLine();
					ImGui::ColorEdit4(lang.visuals_bonecolor.c_str(), reinterpret_cast<float*>(&MenuConfig::BoneColor), ImGuiColorEditFlags_NoInputs);
					Gui.MyCheckBox(lang.visuals_showeyeray.c_str(), &MenuConfig::ShowEyeRay);
					if (MenuConfig::ShowEyeRay) {
						ImGui::SameLine();
						ImGui::ColorEdit4(lang.visuals_eyeraycolor.c_str(), reinterpret_cast<float*>(&MenuConfig::EyeRayColor), ImGuiColorEditFlags_NoInputs);
					}
				}
				ImGui::Separator();
				Gui.MyCheckBox(lang.visuals_showbar.c_str(), &MenuConfig::ShowHealthBar);
				if (MenuConfig::ShowHealthBar) {
					ImGui::Combo(lang.visuals_barpos.c_str(), &MenuConfig::HealthBarType, lang.visuals_heathbarselect, IM_ARRAYSIZE(lang.visuals_heathbarselect));
				}
				ImGui::Separator();

				Gui.MyCheckBox(lang.visuals_weaponesp.c_str(), &MenuConfig::ShowWeaponESP);
				ImGui::SameLine();
				Gui.MyCheckBox(lang.visuals_distance.c_str(), &MenuConfig::ShowDistance);
				ImGui::SameLine();
				Gui.MyCheckBox(lang.visuals_name.c_str(), &MenuConfig::ShowPlayerName);
				ImGui::Separator();

				Gui.MyCheckBox(lang.visuals_line.c_str(), &MenuConfig::ShowLineToEnemy);
				if (MenuConfig::ShowLineToEnemy) {
					ImGui::SameLine();
					ImGui::ColorEdit4(lang.visuals_linecolor.c_str(), reinterpret_cast<float*>(&MenuConfig::LineToEnemyColor), ImGuiColorEditFlags_NoInputs);
				}
			}
			else if (active_tab == 3) { // Radar
				Gui.MyCheckBox(lang.radar_showradar.c_str(), &MenuConfig::ShowRadar);
				ImGui::SameLine();
				if (ImGui::Combo(lang.radar_radarsize.c_str(), &MenuConfig::RadarType, lang.radar_sizeselect, IM_ARRAYSIZE(lang.radar_sizeselect))) {
					switch (MenuConfig::RadarType)
					{
					case 0:
						mp::CircleSize = 2; mp::LineLenght = 6; mp::RadarSize = 300;
						break;
					case 1:
						mp::CircleSize = 5; mp::LineLenght = 10; mp::RadarSize = 600;
						break;
					default:
						break;
					}
				}
			}
			else if (active_tab == 4) { // Settings
				Gui.MyCheckBox(lang.utilities_teamcheck.c_str(), &MenuConfig::TeamCheck);

				static bool buffer1 = false;
				static bool buffer2 = false;
				ImGui::Separator();


				if (ImGui::Checkbox(lang.utilities_closehack.c_str(), &buffer1)) {
					TerminateProcess(GetCurrentProcess(), 0);
				}
				ImGui::Separator();
				if (ImGui::Checkbox(lang.utilities_reloadhack.c_str(), &buffer2)) {
					ProcessMgr.RefindGame();
					gGame.InitAddress();
					buffer2 = false;
				}
				if (ImGui::InputInt(lang.frames.c_str(), &MenuConfig::MaxFrameRate)) {
					if (MenuConfig::MaxFrameRate) Gui.delayticks = (1000000 / MenuConfig::MaxFrameRate) - 5000;
					else Gui.delayticks = 0;
				}
			}
			else if (active_tab == 5) { // Config
				ConfigMenu::RenderConfigMenu();
			}
			ImGui::EndChild();
			ImGui::PopStyleVar();
		}
		ImGui::EndChild();
	}
	ImGui::End();
	ImGui::PopStyleVar();
}
