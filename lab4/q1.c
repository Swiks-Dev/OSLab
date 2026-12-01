#include<stdio.h>
#include<unistd.h>

int main(){
	pid_t pid;
	pid = fork();

	if (pid < 0){
		printf("fork failed\n");
	}

	else if(pid == 0){
		printf("This is the child process, PID = %d, Parent PID = %d\n", getpid(), getppid());
	}

	else{
		printf("This is a parent process. PID = %d, child PID = %d\n", getpid(), pid);
	}
	
	return 0;
}
