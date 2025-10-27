%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

	주파수 - 시간 변환 C 코드 입니다.
	
	입력 파일 input.raw 를 받아서
	출력 파일 result.raw 를 출력합니다.

	Frame_Size는 128, DFT_point 는 128 point 사용

	전체적인 Frame_Work

	Windowing (Hamming Window 사용)

	DFT

	IDFT

	OLA

	의 순서로 진행 된다. => Overlap을 안할 경우 OLA부분은 안해도 됨.