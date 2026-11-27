#pragma once

class VPanel
{
public:
	virtual void* Destr() = 0;
	virtual void* Init(void*) = 0;
	virtual void* Plat(void) = 0;
	virtual void* SetPlat(void*) = 0;
	virtual void* GetHPanel(void) = 0;
	virtual void* SetHPanel(unsigned long) = 0;
	virtual void* PopupWantsFront(void) = 0;
	virtual void* SetPopupWantsFront(bool) = 0;
	virtual void* IsPopup(void) = 0;
	virtual void* SetPopup(bool) = 0;
	virtual void* IsFullyVisible(void) = 0;
	virtual void* SetPos(int, int) = 0;
	virtual void* GetPos(int&, int&) = 0;
	virtual void* SetSize(int, int) = 0;
	virtual void* GetSize(int&, int&) = 0;
	virtual void* SetMinimumSize(int, int) = 0;
	virtual void* GetMinimumSize(int&, int&) = 0;
	virtual void* SetZPos(int) = 0;
	virtual void* GetZPos(void) = 0;
	virtual void* GetAbsPos(int&, int&) = 0;
	virtual void* GetClipRect(int&, int&, int&, int&) = 0;
	virtual void* SetInset(int, int, int, int) = 0;
	virtual void* GetInset(int&, int&, int&, int&) = 0;
	virtual void* Solve(void) = 0;
	virtual void* SetVisible(bool) = 0;
	virtual void* SetEnabled(bool) = 0;
	virtual void* IsVisible(void) = 0;
	virtual void* IsEnabled(void) = 0;
	virtual void* SetParent(VPanel*) = 0;
	virtual void* GetChildCount(void) = 0;
	virtual void* GetChild(int) = 0;
	virtual void* GetParent(void) = 0;
	virtual void* MoveToFront(void) = 0;
	virtual void* MoveToBack(void) = 0;
	virtual void* HasParent(VPanel*) = 0;
	virtual void* GetChildren(void) = 0;
	virtual void* GetName(void) = 0;
	virtual void* GetClassName(void) = 0;
	virtual void* GetScheme(void) = 0;
	virtual void* SendMessage(void*, unsigned int) = 0;
	virtual void* Client(void) = 0;
	virtual void* SetKeyBoardInputEnabled(bool) = 0;
	virtual void* SetMouseInputEnabled(bool) = 0;
	virtual void* IsKeyBoardInputEnabled(void) = 0;
	virtual void* IsMouseInputEnabled(void) = 0;
	virtual void* IsTopmostPopup(void)const = 0;
	virtual void* SetTopmostPopup(bool) = 0;
	virtual void* SetSiblingPin(VPanel*, unsigned char, unsigned char) = 0;
	virtual void* GetInternalAbsPos(int&, int&) = 0;
};