    #include <iostream>
    #include <cstring>
    #include <unistd.h>
    #include <arpa/inet.h>
    #include <cstdio>
    #include <string>
    #include <fstream>
    using namespace std;


    int main() {
        int server_fd = socket(AF_INET, SOCK_STREAM, 0);

        sockaddr_in address;
        address.sin_family = AF_INET;
        address.sin_port = htons(8080);
        address.sin_addr.s_addr = INADDR_ANY;


        int opt = 1;
        setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));



        bind(server_fd, (struct sockaddr*)&address, sizeof(address));
        listen(server_fd, 1);
        int i=1;
        while(true){
            cout << "\n\nWaiting...\n";
            cout<< i++ << endl;      
            int addrlen = sizeof(address);
            int client_fd = accept(server_fd, (struct sockaddr*)&address, (socklen_t*)&addrlen);
            
            char buffer[4096] = {0};
            read(client_fd, buffer, 4096);
            char firstline[50] =  {0};
            for(int i=0;i<40;i++){
                if(buffer[i]=='\n'|| buffer[i]=='\r') break;
                firstline[i] = buffer[i];
            }
            // cout<< buffer << endl;
            // cout << firstline <<endl;
            char method[50] = {0}, path[50] = {0} , version[50] = {0};
            char *cptr = firstline;
            for(int i=0;i<50;i++){
                if(*cptr ==   ' ') {cptr++;break;}
                method[i] = *cptr;
                cptr++;
            }
            for(int i=0;i<50;i++){
                if(*cptr ==   ' '){cptr++;break;}
                path[i] = *cptr;
                cptr++;
            }
            for(int i=0;i<50;i++){
                if(*cptr ==   ' ') {cptr++;break;}
                version[i] = *cptr;
                cptr++;
            }
            

            // cout<< method<<endl;
            // cout<< path<<endl;
            // cout<< version<<endl;
            const char* body;
            const char ROOT_PATH[] = "./www";
            char filename[256];

            /*
                gotta start the normalization shit now
            */



            

            strcpy(filename, ROOT_PATH);
            if(path[0]=='/'){
                if(strlen(path)==1){
                    strcat(filename, "/index.html");
                }
                else
                strcat(filename,path);
            }
            else strcpy(filename,path);
            char ext[50];
            
            char* ext_dot_ptr = path;
            while(*ext_dot_ptr&&*ext_dot_ptr != '.') ext_dot_ptr++;
            if(*ext_dot_ptr)strcpy(ext, ext_dot_ptr);
            else ext[0] = '\0';

            char mime[50] ;
            if(strcmp(ext, ".html")==0) strcpy(mime,"text/html");
            else if(strcmp(ext, ".css")==0) strcpy(mime,"text/css");
            else if(strcmp(ext, ".htm")==0) strcpy(mime,"text/html");
            else if(strcmp(ext, ".js")==0) strcpy(mime,"application/javascript");
            else if(strcmp(ext, ".txt")==0) strcpy(mime,"text/plain");
            else if(strcmp(ext, ".jpg")==0) strcpy(mime,"image/jpeg");
            else if(strcmp(ext, ".jpeg")==0) strcpy(mime,"image/jpeg");
            else if(strcmp(ext, ".png")==0) strcpy(mime,"image/png");
            else if(strcmp(ext, ".gif")==0) strcpy(mime,"image/gif");
            else if(strcmp(ext, ".webp")==0) strcpy(mime,"image/webp");
            else if(strcmp(ext, ".ttf")==0) strcpy(mime,"font/ttf");
            else if(strcmp(ext, ".otf")==0) strcpy(mime,"font/otf");
            else if(strcmp(ext, ".woff")==0) strcpy(mime,"font/woff");
            else if(strcmp(ext, ".woff2")==0) strcpy(mime,"font/woff2");
            else strcpy(mime,"application/octet-stream" );
            if(strcmp(method, "GET")!=0){
                char und_method[200]; 
                char resp405[200] = "GO FUCK YOURSELF AND TRY A DIFFERENT METHOD ONLY GET WORKS BTW";
                sprintf(und_method, "HTTP/1.1 405 Method Not Allowed\r\nContent-Type: text/plain\r\nContent-Length: %lu\r\n\r\n" ,strlen(resp405));        
                write(client_fd, und_method, strlen(und_method));
                write(client_fd, resp405, strlen(resp405) );
                close(client_fd);
                continue;
            }
            if(strcmp(version, "HTTP/1.1")!=0){
                if(strcmp(version, "")==0){
                    char empty_version[200]; 
                    char resp405[200] = "GO FUCK YOURSELF AND TRY A DIFFERENT Version ONLY HTTP/1.1 WORKS BTW";
                    sprintf(empty_version, "HTTP/1.1 400 Bad Request\r\nContent-Type: text/plain\r\nContent-Length: %lu\r\n\r\n" ,strlen(resp405));        
                    write(client_fd, empty_version, strlen(empty_version));
                    write(client_fd, resp405, strlen(resp405) );
                    close(client_fd);
                    continue;
                }
                
                else{
                    char other_version[200]; 
                    char resp405[200] = "GO FUCK YOURSELF AND TRY A DIFFERENT Version ONLY HTTP/1.1 WORKS BTW";
                    sprintf(other_version, "HTTP/1.1 505 HTTP Version Not Supported\r\nContent-Type: text/plain\r\nContent-Length: %lu\r\n\r\n" ,strlen(resp405));        
                    write(client_fd, other_version, strlen(other_version));
                    write(client_fd, resp405, strlen(resp405) );
                    close(client_fd);
                    continue;
                }
            }
            ifstream file(filename, ios::binary);
            if(file.is_open()){
                file.seekg(0, ios::end);
                int size_of_file = file.tellg();
                file.seekg(0, ios::beg);
                char* BUFFER = new char[size_of_file];
                file.read(BUFFER, size_of_file);

                char fileSp[4096];
                
                sprintf(fileSp, "HTTP/1.1 200 OK\r\nContent-Type: %s\r\nContent-Length: %d\r\n\r\n", mime ,size_of_file);        

                write(client_fd, fileSp, strlen(fileSp));
                write(client_fd, BUFFER, size_of_file);

                delete[] BUFFER;
                file.close();
                close(client_fd);
                continue;


            }
            else {
                ifstream file404("404.html", ios::binary);
                file404.seekg(0, ios::end);
                int size_of_404 = file404.tellg();
                file404.seekg(0, ios::beg);
                char* BUFFER = new char[size_of_404];
                file404.read(BUFFER, size_of_404);
                char fileSp[4096];
                
                sprintf(fileSp, "HTTP/1.1 404 NOT FOUND\r\nContent-Type: text/html\r\nContent-Length: %d\r\n\r\n", size_of_404);        
                write(client_fd, fileSp, strlen(fileSp));
                write(client_fd, BUFFER, size_of_404);

                delete[] BUFFER;
                file404.close();
                close(client_fd);
                continue;
                
            }
            

            
        }
        close(server_fd);
    }
