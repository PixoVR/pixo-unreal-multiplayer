
TAG ?= mp-docs


docker: image container

image:
	@echo "Building docs docker image..."
	@docker build . -f documentation/Dockerfile -t ${TAG}

container:
	@echo "Starting docs docker container..."
	@docker run -it --rm ${TAG} -p 8080:443

