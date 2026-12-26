#pragma once
#include "../OS-ImGui/OS-ImGui.h"
#include <cstring>
#include <mutex>

class CView
{
public:
	float Matrix[4][4]{};
	std::mutex MatrixMutex;

	void SetMatrix(const float (&matrix)[4][4])
	{
		std::lock_guard<std::mutex> lock(MatrixMutex);
		memcpy(Matrix, matrix, sizeof(Matrix));
	}

	bool WorldToScreen(const Vec3& Pos, Vec2& ToPos)
	{
		float matrix[4][4];
		{
			std::lock_guard<std::mutex> lock(MatrixMutex);
			memcpy(matrix, Matrix, sizeof(matrix));
		}
		float View = 0.f;
		float SightX = Gui.Window.Size.x / 2, SightY = Gui.Window.Size.y / 2;


		View = matrix[3][0] * Pos.x + matrix[3][1] * Pos.y + matrix[3][2] * Pos.z + matrix[3][3];
		
		if (View <= 0.01)
			return false;

		ToPos.x = SightX + (matrix[0][0] * Pos.x + matrix[0][1] * Pos.y + matrix[0][2] * Pos.z + matrix[0][3]) / View * SightX;
		ToPos.y = SightY - (matrix[1][0] * Pos.x + matrix[1][1] * Pos.y + matrix[1][2] * Pos.z + matrix[1][3]) / View * SightY;
		
		return true;
	}
};
