#pragma once

class CMatSystemSurface {
public:
	void SetCursorAlwaysVisible(bool bVisible) {
		return vmt::call<void>(this, 56, bVisible);
	}
};