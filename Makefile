build:
	cmake --build ./build --parallel
	# make -C ./build
.PHONY : build

run:
	./build/robotic_sim
.PHONY : run


