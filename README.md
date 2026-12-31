# http-server-w-o-nodejs
0 percent vibe coded http server written in C (without using node.js)

Currently wrote server.c which contains socket creation , binding of port and address , listen , accept (a blocking call by default and returns a new file descriptor), recieve and send 
will modularise server.c into .h and .c files and add http get parsers 
aiming for a structure similar to - 
## Planned Project Structure

```text
c-http-server/
├── public/
│   ├── index.html
│   ├── about.html
│   └── style.css
│
├── src/
│   ├── server.c
│   ├── socket.c
│   ├── http.c
│   └── parser.c
│
├── include/
│   ├── socket.h
│   ├── http.h
│   └── parser.h
│
├── Makefile
├── .gitignore
└── README.md
```

will containerize the project in docker in the end 
thank you for reaching the end
will add more info as i code 
one of my fav manga panels for those who reached the end 
![Manga panel](images/osaka.png)


