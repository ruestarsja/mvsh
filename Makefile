# [20] for everything here

src_dir := src
files := main buffer allocation commands mvstdio
srcs := $(foreach file,$(files),$(src)/$(file).c)
objs := $(foreach file,$(files),$(file).o)


### BUILD ###


build_dir := target/build
build_obj_dir := $(build_dir)/obj
build_objs := $(foreach obj,$(objs),$(build_obj_dir)/$(obj))
build_target := $(build_dir)/mvsh

build: $(build_target)

$(build_target): $(build_objs)
	mkdir -p $(build_dir)
	gcc $(build_objs) -o $(build_target)

$(build_objs): $(build_obj_dir)/%.o: $(src_dir)/%.c
	mkdir -p $(build_obj_dir)
	gcc -c $? -o $@


### DEBUG ###


debug_dir := target/debug
debug_obj_dir := $(debug_dir)/obj
debug_objs := $(foreach obj,$(objs),$(debug_obj_dir)/$(obj))
debug_target := $(debug_dir)/mvsh

debug: $(debug_target)

$(debug_target): $(debug_objs)
	mkdir -p $(debug_dir)
	gcc -g $(debug_objs) -o $(debug_target)

$(debug_objs): $(debug_obj_dir)/%.o: $(src_dir)/%.c
	mkdir -p $(debug_obj_dir)
	gcc -g -c $? -o $@


### CLEAN ###


clean:
	rm -rf target