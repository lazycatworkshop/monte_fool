# Monte Fool

"*Anything that can go wrong will go wrong.*"
\- Murphy's Law

## Getting Started

### Environment
A reference Dockerfile:

```console
FROM ubuntu:26.04

# Install minimal tools to run the test
RUN apt-get update && apt-get install -y \
    build-essential \
    git \
    && rm -rf /var/lib/apt/lists/*
```

### Getting the code

```sh
git clone https://github.com/lazycatworkshop/monte_fool.git
```

### Building the project

To build the project, run the following command in the terminal:

```sh
make all
```

To remove created artifacts during the build process:

```sh
make clean
```

## Disclaimer

This material is to explore randomness and does not provide any financial advice.

This material is provided "as is" without any warranty of any kind, express or implied. By using this material, you acknowledge and agree that you are solely responsible for any and all consequences arising from its use. The creators, contributors, and distributors of this material make no representations or warranties regarding its accuracy, completeness, or fitness for any particular purpose.

You assume all risk and responsibility for any loss or damage resulting from the use of this material. In no event shall the creators, contributors, or distributors be liable for any direct, indirect, incidental, special, or consequential damages, or any damages whatsoever, arising out of or in connection with the use or performance of this material.

Use this material at your own risk.

