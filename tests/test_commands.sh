curl -x localhost:9909 -U $PROXY_USER:$PROXY_PASS http://example.com -v
curl -x localhost:9909 -U $PROXY_USER:$PROXY_PASS http://httpbin.org/get -v
curl -x localhost:9909 -U $PROXY_USER:$PROXY_PASS https://www.google.com -v
curl -x localhost:9909 -U $PROXY_USER:$PROXY_PASS https://www.wikipedia.org -v
curl -x localhost:9909 -U $PROXY_USER:$PROXY_PASS http://httpbin.org/delay/5 -v
curl -x localhost:9909 -U $PROXY_USER:$PROXY_PASS http://example.com -v
curl -x localhost:9909 http://example.com -v
