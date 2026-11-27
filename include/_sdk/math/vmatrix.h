#pragma once

class matrix3x4_t {
public: 
	float m[3][4];

	inline float* operator[](int i) {
		return m[i];
	}

	inline const float* operator[](int i) const {
		return m[i];
	}
};

class VMatrix {
public:
	float m[4][4];

	inline float* operator[](int i) {
		return m[i];
	}

	inline const float* operator[](int i) const {
		return m[i];
	}
};