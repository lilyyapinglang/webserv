/*

a stream socket server demo

*/

#include <arpa/inet.h>
#include <errno.h>
#include <netdb.h>
#include <netinet/in.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/wait.h>
#include <unistd.h>

#define PORT "3490" // the port users will be connecting to

#define BACKLOG 10 // how many pending connections queue will hold

void	sigchld_handler(int s)
{
	int	saved_errno;

	(void)s;
	// 1. 备份当前的全局错误码
	saved_errno = errno;
	// 2. 循环回收所有已退出的子进程
	/*
	• waitpid(-1, NULL, WNOHANG) 的参数含义：
	• -1：等待任意一个子进程（不挑特定 PID）。
	• NULL：我不关心子进程是因为什么原因退出的，直接清理掉就行。
	• WNOHANG（No Hang，不挂起/非阻塞）：这是核心！如果没有已经死掉的子进程了，waitpid 立刻返回 0 并结束循环，绝对不要死等（如果死等，主进程就卡死在这里，没法回去继续 accept() 新连接了）
	*/
	while (waitpid(-1, NULL, WNOHANG) > 0)
		;
	// 3. 恢复全局错误码
	errno = saved_errno;
}

void	*get_in_addr(struct sockaddr *socket_addr)
{
	if (socket_addr->sa_family = AF_INET)
		return (&(((struct sockaddr_in *)socket_addr)->sin_addr));
	return (&(((struct sockaddr_in6 *)socket_addr)->sin6_addr));
}

int	main(void)
{
	// listen on socket_fd
	int sockfd; // main listening socket waiting for incoming requests
	int newfd;
	// created when a client connects so you can communicate with them individually

	// structures used configure and store server's own address information
	// we fill out `criteria`
	// pass it to getaddressinfo(),
	// then we get a filtered linked list pointed to by `serverinfo`
	// then use `p` to loop through those results until you successfully bind to one
	struct addrinfo criteria, *servinfo, *addr_pointer;
	// connector's address info
	struct sockaddr_storage their_addr;
	struct sigaction sa;

	int return_value;

	// set to 0 otherwise garbage value
	memset(&criteria, 0, sizeof(criteria));
	// Address Family, IPv4 (AF_INET), IPv6 (AF_INET6),
	//	or don't care (AF_UNSPEC).
	criteria.ai_family = AF_INET;
	// Socket Type,
	// stream socket like TCP (SOCK_STREAM) or a datagram socket like UDP (SOCK_DGRAM).
	criteria.ai_socktype = SOCK_STREAM;
	// extra instructions
	// AI_PAssaivee-> tell getaddrinfo() to automatically fill in your local
	// machine's ip address so we don't have to hardcodr it
	criteria.ai_flags = AI_PASSIVE;

	if ((return_value = getaddrinfo(NULL, PORT, &criteria, &servinfo)) != 0)
	{
		fprintf(stderr, "getaddrinfo: %s\n", gai_strerror(return_value));
		return (1);
	}

	// loop through all filtered results and bind to the first we can

	for (addr_pointer = servinfo; addr_pointer != NULL; addr_pointer = addr_pointer->ai_next)
	{
		if ((sockfd == socket(addr_pointer->ai_family,
					addr_pointer->ai_socktype, addr_pointer->ai_protocol)) ==
			-1)
		{
			perror("server: socketfd creation failed");
			continue ;
		}

		// reuse the addr immediately after restart
		int yes;
		if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof(int)) ==
			-1)
		{
			perror("setsockopt failed");
			exit(1);
		}

		if (bind(sockfd, addr_pointer->ai_addr, addr_pointer->ai_addrlen) == -1)
		{
			close(sockfd);
			perror("server:bind failed");
			continue ;
		}
		break ;
	}

	// all done with this structure
	freeaddrinfo(servinfo);

	// found no addr to bind after loop through all address structure
	if (addr_pointer == NULL)
	{
		fprintf(stderr, "server:fail to bind\n");
		exit(1);
	}
	// bind sucessful, now i want to listen on this sockfd
	if (listen(sockfd, BACKLOG) == -1)
	{
		perror("listen");
		exit(1);
	}

	// reap all dead processes ???
	/*
	这段 sigaction 代码的核心作用是：清理已经结束运行的子进程，防止它们变成占用系统资源的“僵尸进程”（Zombie Processes）。
在多进程服务器中，每当有一个客户端连上来，主进程（父进程）就会调用 fork() 创建一个子进程去专门服务这个客户端。当客户端断开、子进程退出时，如果没有这段代码，系统就会出问题
	*/
	// 1. 指定处理函数
	//告诉操作系统，一旦收到 SIGCHLD 信号，立刻暂停手头的工作，跳去执行 sigchld_handler 函数
	sa.sa_handler = sigchld_handler;
	// 2. 清空信号屏蔽字
	//在执行 sigchld_handler 期间，不额外屏蔽（阻塞）其他信号。
	sigemptyset(&sa.sa_mask);
	// 3. 设置重启标志
	/*
		当父进程正阻塞在 accept() 等待新连接时，如果突然收到 SIGCHLD 信号被打断，accept() 默认会直接报错退出（返回
			-1 并设置 errno = EINTR）。加上 SA_RESTART 后，信号处理完，系统会自动帮父进程重启被中断的 accept()，不会让服务器意外报错崩溃。
	*/
	sa.sa_flags = SA_RESTART;
	// 4. 正式注册
	//把上述规则正式绑定到 SIGCHLD 信号上
	if (sigaction(SIGCHLD, &sa, NULL) == -1)
	{
		perror("sigaction");
		exit(1);
	}

	printf("server: waiting for connections ...\n");

	// main accept loop ()
	while (1)
	{
		// declares a variable used to store the byte size of a socket address structure
		socklen_t socket_addr_size;
		socket_addr_size = sizeof their_addr;
		newfd = accept(sockfd, (struct sockaddr *)&their_addr,
				&socket_addr_size);
		if (newfd == -1)
		{
			perror("accept");
			continue ;
		}

		// Network to Presentation, from binary to readable string
		char s[INET6_ADDRSTRLEN];
		inet_ntop(their_addr.ss_family,
			get_in_addr((struct sockaddr *)&their_addr), s, sizeof(s));

		printf("server: got connetion from %s\n", s);

		// fork and send information from server to client in child process
		if (!fork()) // this is a child process
		{
			// child process does not need server listening socket fd
			close(sockfd);
			if (send(newfd, "Hello World!", 13, 0) == -1)
				perror("send");
			close(newfd);
			exit(0);
		}
		close(newfd); // parent process does not need this
	}
	return (0);
}