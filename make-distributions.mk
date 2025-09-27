%: distributions/%.dockerfile
	mkdir -p out/$@
	docker build -t k584-studio-$@ -f $< .
	docker run --mount type=bind,src=$(shell pwd)/out/$@,dst=/out/pkg k584-studio-$@
