
FROM gcr.io/pixo-bootstrap/docs-docker-base:latest as builder

ARG CACHEBREAKER=https://www.random.org/cgi-bin/randbyte?nbytes=10&format=h

WORKDIR	/build

COPY . .

RUN doxygen -v

ADD $CACHEBREAKER skipcache

# ensure the doxygen stuff is most up to date
RUN cd /build && \
	git submodule update --init --recursive && \
	cd documentation/docs-doxygen && git pull origin main

RUN git fetch --tags

RUN ./documentation/build.sh && \
	eval "$(cat ./documentation/env.sh | grep "PROJECT_URL")" && \
	mkdir -p /var/www/html && \
	mv ./documentation/html /var/www/html/$PROJECT_URL


FROM nginx:1.27.1-alpine3.20

RUN rm -v /etc/nginx/conf.d/default.conf

COPY --from=builder /build/documentation/env.sh ./env.sh
COPY --from=builder /build/documentation/html /tmp

RUN eval "$(cat ./env.sh | grep "PROJECT_URL")" && \
	mkdir -p /var/www/html && \
	mv /tmp/html /var/www/html/$PROJECT_URL
