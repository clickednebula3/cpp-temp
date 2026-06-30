#define Notifications.h      1048 //Custom notification message

//This is our message handler/window procedure
LRESULT CALLBACK WndProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)                      //handle the messages
    {
    case MY_MESSAGE_NOTIFICATION:         //Is a message being sent?
        {
            switch (lParam)               //If so, which one is it?
            {
            case FD_ACCEPT:
                //Connection request was made
                break;

            case FD_CONNECT:
                //Connection was made successfully
                break;

            case FD_READ:
                //Incoming data; get ready to receive
                break;

            case FD_CLOSE:
                //Lost the connection
                break;
            }
        }
        break;

        //Other normal window messages here…

    default: //The message doesn't concern us
        return DefWindowProc(hwnd, message, wParam, lParam);
    }
    break;
}
