# SPDX-License-Identifier: BSD-2-Clause

# globally disable file completions
complete -c wflinfo -f
# first two are required, the rest optional...
set -l platforms 'android cgl gbm glx surfaceless_egl sl wayland wgl x11_egl'
complete -c wflinfo -s p -l platform --description 'Platform type' -ra $platforms
complete -c wflinfo -s a -l api --description 'API type' -ra 'gl gles1 gles2 gles3'

set -l apis "1.0 1.1 1.2 1.3 1.4 1.5 2.0 2.1 3.0 3.1 3.2 3.3 4.0 4.1 4.2 4.3 4.4 4.5 4.6"
complete -c wflinfo -s V -l version --description 'API version' -ra $apis
complete -c wflinfo -l profile --description 'OpenGL profile' -ra 'core compat none'
complete -c wflinfo -s v -l verbose --description 'Print more information'
complete -c wflinfo -l forward-compatible --description 'Create a forward-compatible context'
complete -c wflinfo -l debug-context --description 'Create a debug context'
complete -c wflinfo -l robust-context --description 'Create a robust context'
complete -c wflinfo -l reset-notification' Create a context with reset notification'
complete -c wflinfo -s f -l format --description 'Output format, default original' -ra 'original json'
complete -c wflinfo -s h -l help --description 'Print wflinfo usage information'
