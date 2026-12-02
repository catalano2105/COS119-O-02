# Instructions

Update this document where indicated [look for the brackets!]. Replace text inside the brackets with your own information. For example: Course Name should be the name of this course, and not the generic words "Course Name".

<br>

## Project and Portfolio I (COS119-O 02)

- **Cymon Catalano**
- **November 30, 2026**

This paper addresses some of the topic matter covered in research and activity this week. Be sure to include reference links below to the research and information you used to complete this assignment.

## Topic: Terminal

Professional developers use Terminal daily. It's essential to understand some fundamental commands to use the application.

Update the information below to demonstrate your knowledge on this topic.

**1. Using Terminal, there are essential commands to know.**

Shell: Windows PowerShell.

List the correct Terminal commands to do the actions listed below. Replace **CMD** with the correct command sequence. You can keep or enhance the brief description.

**The last bullet provides an example**.

- `Clear-Host`: Clear the Screen
- `Get-Location`: Print the "Working Directory"
- `Get-ChildItem`: List files and folders
- `Get-ChildItem -Force`: List files and folders, including invisible files
- `Get-ChildItem -Force | Format-Table Mode, LastWriteTime, Name, @{Label="Size (KB)"; Expression={if (-not $_.PSIsContainer) {[math]::Round($_.Length / 1KB, 1)}}}`: List all files and folders, in human readable form
- `Set-Location <folder>`: Change directory
- `Set-Location \`: Change directory, go to root directory
- `Set-Location $HOME`: Change directory and go to user home directory
- `Set-Location ..`: Change directory, go up one folder level
- `Set-Location ..\..`: Change directory, go up two folder levels
- `Set-Location ([Environment]::GetFolderPath('Desktop'))`: Change directory to my desktop!

**2. Using Terminal...**

**Folder Drop:** Try typing "cd" followed by a space, and then drag a folder into terminal and press return. Test this out and describe your results below.

I tried to drag the docs folder into PowerShell, and it said access to the path was denied.

## Topic: Version Control & Git

Version control, also known as revision control, records changes to a file or set of files over time so that you can recall specific versions later. In this class, we are learning Git. Update the information below where indicated.

**1. There are three types of version control.**

The three types of version control are local, centralized, and distributed. Local means the files on the computer store the history, centralized means a saved server where the history of files are kept or stored. Distributed means the copies of files have their own history that goes along with it.

**2. Using Terminal, there are also essential Git commands to know.**

List the correct Git commands to do the actions listed below in Terminal. Replace CMD with the correct command and keep or enhance the brief description.

- `git clone <https-url>`: Clone a repository
- `git config --global user.name "Your Name"`: Set-up a global user name
- `git config --global user.email "your-github-email@example.com"`: Set-up a global email address (to match my GitHub account email)
- `git status`: Shows the current state of your directory and staging area
- `git add <file>`: Add modified files to the next commit
- `git commit -m "Your message"`: Make a commit with a new message
- `git log`: Show my commit history
- `git --help`: Show Git's help screen

**3. Connecting to GitHub using Terminal.**
HTTPS is the the correct way to connect to GitHub in this course. Describe how you connect to GitHub from Terminal using this protocol. What steps do you take?

 step one would be to open the repo on github, then copy the https address from github. Then I open the terminal, and run git clone with the https address that i copy. 

**4. Using .gitignore and Why it's Important**  
Most repositories contain a .gitignore file.

- What is the purpose of this file?
  <br>
  .gitignore tells the repo what untracked files to leave out when commiting so that unneccessary or secure files remain local and not shared.  

- What is the "**.DS_Store**" file and why would you want to ignore it?
  <br>
  .DS_store is a setting inside a folder that keeps track of preferences like window size. these files are ignored in GIT repositories because they hold no relevance to actual code or project logic, and are platform specific. 

- What other file or folder would you want to add to a .gitignore file and why?
  <br>
  Other files i would want to put in GitIgnore include things like .env and .env.local, and files containing API keys or Db passwords, and tokens. Committing those files would compromise security and expose data or credentials. 

<br>

# Reference Links

Replace the example references below with your own links and recommended resources. It is acceptable to provide multiple links for a single topic and to use material provided to you in this class. You are encouraged to link to your own independent research as well.

Microsoft Learn helped me understand how to use PowerShell commands to find the path to the docs folder when dragging it into the terminal did not work.

**Terminal Commands**  
[Microsoft Learn: Windows PowerShell commands](https://learn.microsoft.com/en-us/powershell/module/microsoft.powershell.management/?view=powershell-5.1)

**Three Types of Version Control**  
[Pro Git: About Version Control](https://git-scm.com/book/en/v2/Getting-Started-About-Version-Control) 

**Git Commands**  
[Git command reference](https://git-scm.com/docs)



**Connecting to GitHub using Terminal**  
[GitHub Docs: Cloning with HTTPS URLs](https://docs.github.com/en/get-started/git-basics/about-remote-repositories#cloning-with-https-urls)

**Using .gitignore and Why it's Important**  
[Git documentation: .gitignore](https://git-scm.com/docs/gitignore)
