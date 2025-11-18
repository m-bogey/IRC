ft_IRC is a 42 school team project where you need to recreate from scratch an IRC server, according to the . Coding in C++98, this server should follow the standard protocols such as RFC 2812 and RFC 1459. 
 
Clone the repository and enter it :

  git clone https://github.com/sponthus/IRC
  cd IRC
  make

Run
From the project directory, enter :

  ./ircserv [port] [password]
 
 Server commands handled

    PASS allows you to enter server password
    NICK allows you to give your nickname or change it later
    USER allows you to give your username
    JOIN allows you to join 1 or more channel(s), or create them if they don't exist
    PART allows you to leave 1 or more channel(s)
    PRIVMSG allows you to send a message, to a channel or a specific nickname
    KICK allows you to kick someone from a channel
    INVITE allows you to invite someone to a channel you're in
    TOPIC allows you to either see the topic of a channel, or change it
    WHO with a channel, allows you to see who is connected on a channel
    MODE with options to add/remove: i: invitation only channel k: key-protected channel o: add/remove operator privilege on channel l: user limit on channel
    QUIT leaves the server, you can add a message

ebriere / m-bogey
